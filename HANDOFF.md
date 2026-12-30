# Android Lazy JIT Host Integration Handoff

## Status and deliverables

The merged work on `main` (PRs #1–#3) provides a modular CommonLibSSE Android ARM64 foundation:

- `RE::Platform` and `RE::Arch` platform/ELF/ARM64 support; a C-only `CommonLibBridge`; `REL::ID` and `REL::Relocation`; ARM64 `SKSE::Trampoline`; Win32 type shims; and `RE::ABI::Win64VTable`.
- `SKSE::PluginLoader` scans a plugin directory, opens `.so` files, validates `SKSEPlugin_Version` or legacy `SKSEPlugin_Query`, calls `SKSEPlugin_Load`, and dispatches registered messages.
- `patcher.py` and 1,218 patched headers under `include/RE/`; `libTestPlugin.so` compiles selected engine headers and checks layouts at compile time.
- NDK r25c / Android API 29 / `arm64-v8a` CI builds and uploads both `libCommonLibSSE.so` and `libTestPlugin.so`. The post-merge `main` run 52662732336 passed; both uploaded files were verified as ELF64 AArch64.
- A native host smoke test loaded the test plugin, delivered `DATA_LOADED`, and shut it down cleanly. This is not an Android or game-runtime test.

The target supplied for the next phase is The Elder Scrolls V: Skyrim Anniversary Edition `0.1.3905696`. Treat this as the requested target identifier; it has not yet been independently mapped to the Lazy JIT APK's engine image or address database.

## Not yet verified

- Loading on-device through Android's linker, including availability and ABI compatibility of `libc++_shared.so`, permissions, and the APK's actual library search paths.
- Live Lazy JIT memory reads/writes, address resolution, or hooks in the target process.
- AArch64-to-Win64 calling-convention thunks or MSVC virtual dispatch/vtable behavior. Raw vtable-slot lookup is not a safe cross-ABI call.
- Whether the hardcoded documents/plugin path matches the APK's package and storage model. The current default is `/sdcard/Android/data/com.bethesda.skyrim/files/SKSE/Plugins`.
- A real runtime-version value: legacy `SKSEPlugin_Query` currently receives `runtimeVersion == 0`; `SKSEPlugin_Version.compatibleVersions` is not enforced.
- Compatibility with stock SKSE plugins. The current `SKSE::LoadInterface` is project-defined and is not established as the target host's or desktop SKSE's ABI.
- Any game-engine initialization, host callback behavior, or live `SkyrimSE.exe`-equivalent runtime image. The exact Android process/module identity is still to be confirmed.

## Existing C ABI and host responsibilities

The public host boundary is `include/CommonLibBridge.h`; host code should use this C ABI, not depend on the C++ ABI.

`CommonLibHostCallbacks` contains five function pointers:

| Callback | Host responsibility |
| --- | --- |
| `resolve_address(context, table, id)` | Resolve a host-known symbol/ID to an absolute address; return `0` when unresolved. Note: current `REL` table lookup uses registered arrays and does not yet route through this callback. |
| `install_hook(context, target, replacement, original)` | Ask the host to install a hook and, when supported, write the original/trampoline address to `original`. Define and document return values and thread requirements in the wrapper; the current ABI does not specify their meaning. |
| `read_memory(context, address, destination, size)` | Safely copy readable target-process bytes; define success/failure values and ensure the address/range is valid. |
| `write_memory(context, address, source, size)` | Safely write target-process bytes only where the host permits it; define success/failure values and required memory-protection behavior. |
| `on_log(context, priority, message)` | Forward diagnostics to host logging. May be omitted; CommonLib also writes through its platform logger. |

Keep the callback table, `host_context`, and any memory they reference valid for the entire initialized lifetime. The wrapper must define callback thread-safety, lifetime, error handling, and whether callbacks may be invoked from loader/event threads. Do not treat unresolved addresses or failed memory operations as success.

### Startup, offsets, events, and teardown

The intended host lifecycle is:

1. Load `libCommonLibSSE.so` (and make its required C++ runtime dependencies available); resolve the exported C functions.
2. Before initialization, optionally call `CommonLib_SetPluginDirectory(path)`. Null/empty selects the current hardcoded default.
3. Register offset arrays using `CommonLib_RegisterOffsetTable(name, entries, count)`.
4. Call `CommonLib_Initialize(&config)` with `abi_version == 1` and a valid callback table/context.
5. After host lifecycle transitions, call `CommonLib_DispatchEvent(type, payload, payload_size)`. The payload pointer is used synchronously and must remain valid for the duration of the call.
6. Call `CommonLib_Shutdown()` before unloading the library or invalidating callback context.

**Important current ordering caveat:** the requested conceptual sequence `Initialize -> RegisterOffsetTable -> DispatchEvent -> Shutdown` is not safe for plugin startup with the current implementation. `CommonLib_Initialize` immediately scans and loads plugins, so a plugin's `SKSEPlugin_Load` can attempt relocations before offsets registered afterward exist. Until initialization is changed to defer plugin loading or provide a separate load step, set the directory and register all offsets **before** `CommonLib_Initialize`. Shutdown unloads plugins and clears offset tables and host callback state. Check every returned status; dispatch currently returns success even if no plugin listener received the event.

## Next-session phased device checklist

Use the target device/emulator, the exact APK build, and the host's supported plugin-loading mechanism. Capture the APK version/hash, Android API level, process/package name, module names, and library search paths before interpreting results.

1. **Library load and logs:** install/copy the core library and its required dependencies only to a host-supported location. Start the app and use `adb logcat -c`, then `adb logcat -v time | grep -E 'CommonLibSSE|linker|dlopen'`. Confirm successful `dlopen`, bridge initialization, and no missing `libc++_shared.so` or symbol errors. Confirm the host can retain/use the library handle.
2. **Plugin discovery and `DATA_LOADED`:** configure a test plugin directory, confirm a deterministic scan and a “Loaded plugin” log, then have the host dispatch `COMMONLIB_EVENT_DATA_LOADED`. Verify the test plugin listener runs once and that shutdown unloads it. Also test missing directory, invalid plugin metadata, and repeat initialization behavior.
3. **Offset table and memory read:** identify the actual target module and version-specific address source; register a small known table before initialization. Have the host resolve one known ID and read a harmless, documented range. Compare the result with an independently obtained expected value. Test unknown IDs and unreadable ranges fail explicitly. Do not guess offsets from the version string.
4. **Function hook and ABI thunk:** only after offsets and memory access are validated, use a reversible hook on a known, non-critical test function. Establish the target's actual AArch64/Win64 boundary and implement/test the required calling-convention and register/stack preservation thunk before invoking engine virtual methods. Verify original-call behavior, hook removal/cleanup, and logs; do not infer MSVC vtable compatibility from a successful raw slot lookup.

Record device model, OS/API level, APK hash, module/base information, exact test inputs, return codes, and relevant logcat output for each phase. Stop at the first failed phase and preserve logs before changing offsets or hook code.

## Recommended first implementation task

Make the plugin directory and target runtime/module identity explicit in a versioned `CommonLibHostConfig` (`abi_version = 2`), and write the C++ host integration wrapper for the Lazy JIT APK. Keep ABI v1 behavior or reject unsupported versions explicitly; do not silently reinterpret the old struct. Include explicit runtime-version propagation to `QueryInterface`, documented callback result/threading semantics, and a startup design that makes offsets available before plugins' `SKSEPlugin_Load` runs. First determine the APK's actual module/runtime identity and host loading contract; do not assume a literal `SkyrimSE.exe` exists in the Android process.
