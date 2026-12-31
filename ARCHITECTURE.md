# CommonLibSSE Android Architecture

## Module graph

- `RE::Platform` owns Android process and OS boundaries: `mprotect`, `dlopen`, `dlsym`, `dlclose`, logcat, and Android directories.
- `RE::Arch` owns ELF module discovery and ARM64 patch primitives.
- `REL::ID` and `REL::Relocation` resolve engine offsets through `CommonLibBridge`.
- `SKSE::PluginLoader` scans the configured plugin directory, validates SKSE metadata, loads each plugin, and exposes the messaging interface. `SKSE::Trampoline` allocates ARM64 trampoline storage.
- `REX::W32` provides Win32 scalar and handle compatibility for ported headers.
- `CommonLibBridge` is the only C ABI boundary. It owns callback state and offset tables.
- `libTestPlugin.so` compiles selected patched engine headers, instantiates their key types, and links against `libCommonLibSSE.so`.

## ABI layout

Keep Windows x64 `sizeof`, member offsets, enums, and `static_assert` checks unchanged. ARM64 uses AArch64 PCS and Itanium C++ ABI; virtual dispatch layouts must be audited rather than assumed. The patcher marks virtual declarations with `TODO(ABI):`.

`CommonLibHostCallbacks` and `CommonLibHostConfig` use fixed primitive types and a single `extern "C"` ABI version field. ABI v2 uses `plugin_directory` and `runtime_version` initialization fields. Host callbacks never receive C++ types. Rebuild both sides when `abi_version` changes.

Plugins must be built with the same Android NDK and C++ ABI as CommonLibSSE. They export a version-data object named `SKSEPlugin_Version` (or legacy `SKSEPlugin_Query`) and `SKSEPlugin_Load`. If the host supplies a nonzero runtime, version-data plugins must list that exact version in `compatibleVersions`; legacy query plugins receive the runtime in `QueryInterface`. `RE::ABI::CallWin64VTableSlot` bounds-checks a verified MSVC slot and routes invocation through a host `Win64CallThunk`; its minimal register frame maps integer/pointer arguments between AArch64 `X0-X3` and Win64 `RCX/RDX/R8/R9`. It does not implement a JIT execution backend or cover floating-point/stack arguments.

## Starter engine slice

The starter plugin exercises `BSFixedString` empty/copy lifetime handling, the
`TESDataHandler` and `PlayerCharacter` singleton globals, and field-only
`TESForm`/`TESObjectREFR` reads. Their Skyrim SE Address Library IDs are 514141
and 517014 respectively; `REL::ID` indices resolve through the host's default
offset table, which the Lazy JIT wrapper binds to its configured target module.
The offset-file value `0` marks an unresolved ID and remains a null address.
Singleton getters return null when the host has not supplied an address. The
selected classes' `TODO(ABI)` virtual slots remain unaudited for invocation:
the Android test plugin does not dispatch through engine-owned vtables or call
Win64 functions directly.

## Host integration

1. Load `libCommonLibSSE.so`.
2. Supply `resolve_address`, `install_hook`, `read_memory`, `write_memory`, and `on_log`.
3. Pass the host-owned plugin directory and target `SkyrimSE.exe` runtime version in `CommonLibHostConfig.plugin_directory` and `CommonLibHostConfig.runtime_version`.
4. Register named offset arrays with `CommonLib_RegisterOffsetTable` before initialization, because plugin loading begins during `CommonLib_Initialize`.
5. Call `CommonLib_Initialize`; `abi_version` must equal `COMMONLIB_ABI_VERSION` (2). `CommonLib_SetPluginDirectory` remains a compatibility helper and must be called before initialization and registration.
6. Initialization scans `/sdcard/Android/data/com.bethesda.skyrim/files/SKSE/Plugins` by default; each valid plugin gets a `LoadInterface` and can register lifecycle listeners.
7. Dispatch host-neutral events with `CommonLib_DispatchEvent` using `CommonLibEventType` values such as `COMMONLIB_EVENT_DATA_LOADED` and `COMMONLIB_EVENT_POST_LOAD_GAME`.
8. Call `CommonLib_Shutdown` during library unload to unregister listeners and close plugins.

## Plugin integration build

The Android CI build produces `libCommonLibSSE.so` and `libTestPlugin.so` with NDK r25c, API 29, and C++20. Install the core library where the host linker can resolve it and place plugin `.so` files under the configured `SKSE/Plugins` directory. `host_bridge/LazyJITHost.cpp` accepts the actual plugin directory, packed runtime version, target module name, and offset-file path as arguments. It resolves a loaded ELF module and reads relative offsets from the supplied file (one decimal or hexadecimal address per ID, with `#` comments). Its hook callback delegates to the optional exported `LazyJIT_InstallArm64Hook` host API; the APK owns the actual executable-memory/trampoline policy and must provide that function for hook requests to succeed.
