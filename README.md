# CommonLIB

CommonLibSSE Android ARM64 bootstrap and port.

This repository bootstraps a modular C++20 `libCommonLibSSE.so` for Android API 29.

```sh
mkdir build && cd build
cmake .. \
  -DCMAKE_SYSTEM_NAME=Android \
  -DCMAKE_SYSTEM_VERSION=29 \
  -DCMAKE_ANDROID_ARCH_ABI=arm64-v8a \
  -DCMAKE_ANDROID_NDK=/path/to/android-ndk-r25c \
  -DCMAKE_ANDROID_STL_TYPE=c++_shared
cmake --build . --parallel
```

Port upstream headers with:

```sh
python3 patcher.py upstream/include/RE include/RE
```

Only public C ABI integration details are in `include/CommonLibBridge.h`; host-facing code must not include C++ library headers.

## Win64 JIT calls from ARM64

`RE::ABI::CallWin64VTableSlot` bounds-checks a verified MSVC vtable slot and passes
the first four integer/pointer arguments through the host's `Win64CallThunk`.
The helper maps AArch64 `X0-X3` values to Win64 `RCX/RDX/R8/R9` and maps integer
return `RAX` back to `X0`. The Lazy JIT host must implement the thunk to enter its
Win64 JIT execution context. Floating-point, vector, variadic, and stack arguments
require signature-specific support and are not covered by this minimal interface.

`SKSE::Trampoline` is a bounded allocator over caller-provided storage and can emit
an AArch64 absolute branch island. It does not allocate executable memory, relocate
overwritten function instructions, or patch code. The host must provide memory with
the appropriate permissions and handle target-entry patching under its own policy.
