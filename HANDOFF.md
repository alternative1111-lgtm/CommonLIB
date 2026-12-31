# Android ARM64 CommonLibSSE Handoff

## Current state

The Android CI workflow builds `libCommonLibSSE.so` and `libTestPlugin.so` with NDK r25c,
API 29, arm64-v8a, C++20, and `c++_shared`. Local host-toolchain builds are available,
while a successful Android r25c artifact build still requires CI or a local NDK.
The current branch tip has passed the host Release build and all three CTest cases,
but has not been built with NDK r25c: the latest GitHub Actions run is
`action_required` on an earlier commit, and downloading the NDK locally was blocked
by DNS resolution for `dl.google.com`.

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

## Step 2: ARM64 trampoline and Win64 call bridge

`SKSE::Trampoline` now allocates from caller-owned code memory with checked alignment and
bounds, and emits an AArch64 absolute branch island. The caller still owns executable-memory
permissions, entry patching, and relocation of any overwritten instructions. The Win64 vtable
helper bounds-checks slots and maps the first four integer/pointer arguments through the
host-supplied `Win64CallThunk`. The APK must provide the JIT backend; floating-point and stack
arguments remain outside this minimal bridge.

## Vertical-slice MVP plan

1. Host config and Lazy JIT bridge: complete. The bridge takes host paths/runtime as
   inputs and registers offsets before plugin initialization.
2. ARM64 trampoline and Win64 calling-convention bridge: CommonLib primitives are in
   place and unit-tested. A real host run still requires the APK's JIT-specific thunk
   implementation and executable-memory hook adapter.
3. Minimal `RE` engine slice: starter path implemented for `BSFixedString`
   empty/copy lifetime handling, `TESDataHandler` and `PlayerCharacter` singleton
   globals, and field-only `TESForm`/`TESObjectREFR` reads. Their Skyrim SE
   Address Library IDs (514141 and 517014) resolve from the host's default
   offset table. `libTestPlugin.so` exercises these paths and exposes
   `CommonLibTestPlugin_GetCoreSliceState`; zero values in the offset file
   represent unresolved addresses. Engine calls and dispatch through
   the selected classes' `TODO(ABI)` vtables remain unsupported pending an
   integrated Win64 JIT invocation thunk; do not treat Step 3 as complete until
   the chosen plugin's required engine calls and virtual slots are verified.
