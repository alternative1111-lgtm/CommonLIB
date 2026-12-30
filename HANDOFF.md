# Android ARM64 CommonLibSSE Handoff

## Current state

The Android CI workflow builds `libCommonLibSSE.so` and `libTestPlugin.so` with NDK r25c,
API 29, arm64-v8a, C++20, and `c++_shared`. Local host-toolchain builds are available,
while a successful Android r25c artifact build still requires CI or a local NDK.

## Step 1: Host initialization ABI

ABI v2 adds these fields to `CommonLibHostConfig`:

- `plugin_directory`: actual host APK plugin directory.
- `runtime_version`: target `SkyrimSE.exe` runtime version. The example packs 1.6.640 as
  `0x01000640`; hosts may choose their own encoding if plugins receive it consistently.

Hosts must set `abi_version = COMMONLIB_ABI_VERSION` (2). `runtime_version` is passed
unchanged to legacy `SKSEPlugin_Query` implementations; the host chooses and documents
its packing/format. `CommonLib_SetPluginDirectory` remains available for compatibility,
but the initialization config is authoritative when `plugin_directory` is non-empty.

The standalone integration example is `host_bridge/LazyJITHost.cpp`. It accepts the plugin
directory, packed runtime version, module name, and offset-file path as arguments instead of
hardcoding host paths or the target runtime.

The wrapper registers its offset table before initialization so plugins can resolve offsets
inside `SKSEPlugin_Load`. Its `process_vm_readv`/`process_vm_writev` callbacks demonstrate
same-process memory access. `InstallHook` delegates to the optional
`LazyJIT_InstallArm64Hook` export; without that host function, hook requests fail explicitly.

## Next-session action plan

1. Complete host-driven initialization and the integration wrapper (done).
2. Discover the loaded ELF module and load/register relative offsets before initialization
   (done). The wrapper now delegates hook installation to the optional host export
   `LazyJIT_InstallArm64Hook`; the APK must provide its approved executable-memory/
   trampoline implementation for requests to succeed.
3. Validate `compatibleVersions` against the supplied runtime (done for nonzero runtimes).
4. Run and publish Android NDK r25c CI artifacts (done for the current host-integration
   implementation; both ARM64 shared libraries were verified and uploaded).
