#pragma once

/// Central precompiled-header candidate for CommonLibSSE Android builds.
#if defined(__ANDROID__)
#include <android/log.h>
#else
#include <cstdio>
inline constexpr int ANDROID_LOG_DEBUG = 3;
inline constexpr int ANDROID_LOG_INFO = 4;
#endif
#include <dlfcn.h>
#include <link.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>
