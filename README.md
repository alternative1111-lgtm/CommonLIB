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
