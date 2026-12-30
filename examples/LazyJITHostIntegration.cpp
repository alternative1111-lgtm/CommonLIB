#include "CommonLibBridge.h"

#include <dlfcn.h>
#include <sys/uio.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <cstring>

namespace {

struct LazyJITHostContext {
    uintptr_t imageBase;
    const char* logTag;
};

uintptr_t ResolveAddress(void* context, const char* table, uint32_t id)
{
    const auto* host = static_cast<const LazyJITHostContext*>(context);
    if (!host || !table) {
        return 0;
    }

    // Replace this lookup with the host's actual SkyrimSE.exe offset table.
    static const uintptr_t exampleTable[] = { 0x1000, 0x2400, 0x4800 };
    return id < sizeof(exampleTable) / sizeof(exampleTable[0])
               ? host->imageBase + exampleTable[id]
               : 0;
}

uint32_t InstallHook(void* context, uintptr_t target,
                     uintptr_t replacement, uintptr_t* original)
{
    (void)context;
    if (!target || !replacement) {
        return 0;
    }

    // Adapter point only: this example deliberately cannot install an ARM64 hook.
    // Production hosts must replace this with their validated trampoline/patch implementation
    // and return success only after saving the original entry and installing the patch.
    if (original) {
        *original = 0;
    }
    return 0;
}

uint32_t ReadMemory(void* context, uintptr_t address, void* destination, size_t size)
{
    (void)context;
    if (!address || !destination || size == 0) {
        return 0;
    }
    iovec local{ destination, size };
    iovec remote{ reinterpret_cast<void*>(address), size };
    return ::process_vm_readv(::getpid(), &local, 1, &remote, 1, 0) == static_cast<ssize_t>(size)
               ? 1
               : 0;
}

uint32_t WriteMemory(void* context, uintptr_t address, const void* source, size_t size)
{
    (void)context;
    if (!address || !source || size == 0) {
        return 0;
    }
    iovec local{ const_cast<void*>(source), size };
    iovec remote{ reinterpret_cast<void*>(address), size };
    return ::process_vm_writev(::getpid(), &local, 1, &remote, 1, 0) == static_cast<ssize_t>(size)
               ? 1
               : 0;
}

void OnLog(void* context, int priority, const char* message)
{
    const auto* host = static_cast<const LazyJITHostContext*>(context);
    std::fprintf(
        stderr, "[%s:%d] %s\n",
        host && host->logTag ? host->logTag : "LazyJIT",
        priority, message ? message : "");
}

template <typename Function>
Function ResolveSymbol(void* library, const char* name)
{
    return reinterpret_cast<Function>(dlsym(library, name));
}

}

int main()
{
    LazyJITHostContext host{
        .imageBase = 0x7000000000ULL,
        .logTag = "LazyJITHost"
    };

    // A real APK obtains this base from process maps or the host ELF loader.

    void* commonLib = dlopen("libCommonLibSSE.so", RTLD_LAZY | RTLD_LOCAL);
    if (!commonLib) {
        std::fprintf(stderr, "dlopen(libCommonLibSSE.so): %s\n", dlerror());
        return 1;
    }

    auto initialize = ResolveSymbol<int32_t (*)(const CommonLibHostConfig*)>(
        commonLib, "CommonLib_Initialize");
    auto setPluginDirectory = ResolveSymbol<int32_t (*)(const char*)>(
        commonLib, "CommonLib_SetPluginDirectory");
    auto registerOffsetTable = ResolveSymbol<int32_t (*)(const char*, const uintptr_t*, size_t)>(
        commonLib, "CommonLib_RegisterOffsetTable");
    auto dispatchEvent = ResolveSymbol<int32_t (*)(uint32_t, const void*, size_t)>(
        commonLib, "CommonLib_DispatchEvent");
    auto shutdown = ResolveSymbol<void (*)(void)>(
        commonLib, "CommonLib_Shutdown");
    if (!initialize || !registerOffsetTable || !dispatchEvent || !shutdown) {
        std::fprintf(stderr, "libCommonLibSSE.so is missing required exports\n");
        dlclose(commonLib);
        return 1;
    }

    static const CommonLibHostCallbacks callbacks{
        ResolveAddress,
        InstallHook,
        ReadMemory,
        WriteMemory,
        OnLog
    };
    static const char pluginDirectory[] =
        "/sdcard/Android/data/com.bethesda.skyrim/files/SKSE/Plugins";

    const CommonLibHostConfig config{
        .abi_version = COMMONLIB_ABI_VERSION,
        .host_name = "Lazy JIT Android APK",
        .host_context = &host,
        .callbacks = &callbacks,
        .plugin_directory = pluginDirectory,
        .runtime_version = 0x01000640u
    };

    // Register offsets before initialization: plugin SKSEPlugin_Load may resolve them immediately.
    static const uintptr_t exampleOffsets[] = { 0x1000, 0x2400, 0x4800 };
    if (registerOffsetTable("SkyrimSE", exampleOffsets,
                            sizeof(exampleOffsets) / sizeof(exampleOffsets[0])) != 0) {
        dlclose(commonLib);
        return 1;
    }

    // This call is optional with ABI v2. It demonstrates the compatibility API.
    if (setPluginDirectory) {
        (void)setPluginDirectory(pluginDirectory);
    }

    if (initialize(&config) != 0) {
        dlclose(commonLib);
        return 1;
    }

    (void)dispatchEvent(COMMONLIB_EVENT_DATA_LOADED, nullptr, 0);
    shutdown();
    dlclose(commonLib);
    return 0;
}
