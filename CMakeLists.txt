cmake_minimum_required(VERSION 3.19)

project(CommonLibSSE-Android LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64" AND NOT ANDROID_ABI STREQUAL "arm64-v8a")
    # The library is ARM64-first; allow an explicit native host build for API smoke tests.
endif()

file(GLOB_RECURSE COMMONLIB_PLATFORM_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(CommonLibSSE SHARED ${COMMONLIB_PLATFORM_SOURCES})
set_target_properties(CommonLibSSE PROPERTIES
    OUTPUT_NAME "CommonLibSSE"
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

target_include_directories(CommonLibSSE PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_compile_options(CommonLibSSE PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -ffunction-sections
    -fdata-sections
)

target_compile_options(CommonLibSSE PRIVATE "-include${CMAKE_CURRENT_SOURCE_DIR}/include/PCH.h")

if(ANDROID)
    target_link_libraries(CommonLibSSE PRIVATE log dl)
else()
    find_library(ANDROID_LOG_LIBRARY log)
    if(ANDROID_LOG_LIBRARY)
        target_link_libraries(CommonLibSSE PRIVATE ${ANDROID_LOG_LIBRARY} dl)
    else()
        target_link_libraries(CommonLibSSE PRIVATE dl)
    endif()
endif()

install(TARGETS CommonLibSSE
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
