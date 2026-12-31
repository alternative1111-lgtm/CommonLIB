cmake_minimum_required(VERSION 3.19)

project(CommonLibSSE-Android LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(CommonLibSSE SHARED
    src/CommonLibBridge.cpp
    src/RE/B/BSFixedString.cpp
    src/RE/P/PlayerCharacter.cpp
    src/RE/T/TESDataHandler.cpp
    src/RE/Arch/ARM64Arch.cpp
    src/RE/Platform/AndroidPlatform.cpp
    src/SKSE/PluginLoader.cpp
)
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

add_library(TestPlugin SHARED src/TestPlugin/TestPlugin.cpp)
set_target_properties(TestPlugin PROPERTIES
    OUTPUT_NAME "TestPlugin"
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)
target_include_directories(TestPlugin PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_options(TestPlugin PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -ffunction-sections
    -fdata-sections
    "-include${CMAKE_CURRENT_SOURCE_DIR}/include/PCH.h"
)
target_link_libraries(TestPlugin PRIVATE CommonLibSSE)

add_library(LazyJITHostBridge OBJECT host_bridge/LazyJITHost.cpp)
target_include_directories(LazyJITHostBridge PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_options(LazyJITHostBridge PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

if(BUILD_TESTING)
    add_executable(TrampolineAllocatorTest tests/TrampolineAllocatorTest.cpp)
    target_include_directories(TrampolineAllocatorTest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_compile_options(TrampolineAllocatorTest PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME TrampolineAllocatorTest COMMAND TrampolineAllocatorTest)

    add_executable(Win64VTableThunkTest tests/Win64VTableThunkTest.cpp)
    target_include_directories(Win64VTableThunkTest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_compile_options(Win64VTableThunkTest PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME Win64VTableThunkTest COMMAND Win64VTableThunkTest)

    add_executable(EngineSliceSingletonTest tests/EngineSliceSingletonTest.cpp)
    target_include_directories(EngineSliceSingletonTest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_compile_options(EngineSliceSingletonTest PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        "-include${CMAKE_CURRENT_SOURCE_DIR}/include/PCH.h"
    )
    target_link_libraries(EngineSliceSingletonTest PRIVATE CommonLibSSE)
    add_test(NAME EngineSliceSingletonTest COMMAND EngineSliceSingletonTest)
endif()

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

install(TARGETS TestPlugin
    LIBRARY DESTINATION lib/SKSE/Plugins
)
