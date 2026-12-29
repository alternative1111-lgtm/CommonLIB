# CommonLibSSE Android Architecture

## Module graph

- `RE::Platform` owns Android process and OS boundaries: `mprotect`, `dlopen`, `dlsym`, `dlclose`, logcat, and Android directories.
- `RE::Arch` owns ELF module discovery and ARM64 patch primitives.
- `REL::ID` and `REL::Relocation` resolve engine offsets through `CommonLibBridge`.
- `SKSE::Trampoline` allocates ARM64 trampoline storage.
- `REX::W32` provides Win32 scalar and handle compatibility for ported headers.
- `CommonLibBridge` is the only C ABI boundary. It owns callback state and offset tables.

## ABI layout

Keep Windows x64 `sizeof`, member offsets, enums, and `static_assert` checks unchanged. ARM64 uses AArch64 PCS and Itanium C++ ABI; virtual dispatch layouts must be audited rather than assumed. The patcher marks virtual declarations with `TODO(ABI):`.

`CommonLibHostCallbacks` and `CommonLibHostConfig` use fixed primitive types and a single `extern "C"` ABI version field. Host callbacks never receive C++ types. Rebuild both sides when `abi_version` changes.

## Host integration

1. Load `libCommonLibSSE.so`.
2. Supply `resolve_address`, `install_hook`, `read_memory`, `write_memory`, and `on_log`.
3. Call `CommonLib_Initialize`.
4. Register named offset arrays with `CommonLib_RegisterOffsetTable`.
5. Dispatch host-neutral events with `CommonLib_DispatchEvent`.
6. Call `CommonLib_Shutdown` during library unload.
