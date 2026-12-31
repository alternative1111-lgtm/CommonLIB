#include "CommonLibBridge.h"

#include <dlfcn.h>
#include <link.h>
#include <sys/uio.h>
#include <unistd.h>

#if defined(__ANDROID__)
#include <android/log.h>
#endif

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

using LazyJITHookInstaller = uint32_t (*)(void* context, uintptr_t target,
                                          uintptr_t replacement, uintptr_t* original);

struct LazyJITHostContext {
    uintptr_t imageBase;
    const char* defaultOffsetTable;
    const char* logTag;
    LazyJITHookInstaller installArm64Hook;
    void* hookContext;
    std::unordered_map<std::string, std::vector<uintptr_t>> offsetTables;
};

struct ModuleSearch {
    const char* name;
    uintptr_t base;
};

int FindModule(dl_phdr_info* info, size_t, void* context)
{
    auto* search = static_cast<ModuleSearch*>(context);
    if (!search || !info || !info->dlpi_name || !*info->dlpi_name) {
        return 0;
    }
    if (std::strstr(info->dlpi_name, search->name)) {
        search->base = static_cast<uintptr_t>(info->dlpi_addr);
        return 1;
    }
    return 0;
}

uintptr_t FindModuleBase(const char* moduleName)
{
    if (!moduleName || !*moduleName) {
        return 0;
    }
    ModuleSearch search{ moduleName, 0 };
    ::dl_iterate_phdr(FindModule, &search);
    return search.base;
}

bool LoadOffsetTable(const char* path, uintptr_t imageBase,
                     std::vector<uintptr_t>* addresses)
{
    if (!path || !addresses || imageBase == 0) {
        return false;
    }
    std::ifstream input(path);
    if (!input) {
        return false;
    }

    std::vector<uintptr_t> loaded;
    std::string line;
    while (std::getline(input, line)) {
        const auto first = line.find_first_not_of(" \t\r");
        if (first == std::string::npos || line[first] == '#') {
            continue;
        }
        const auto last = line.find_last_not_of(" \t\r");
        const std::string value = line.substr(first, last - first + 1);
        if (value.empty() || value.front() == '-') {
            return false;
        }

        errno = 0;
        char* end = nullptr;
        const int base = value.size() > 2 && value[0] == '0' &&
                                 (value[1] == 'x' || value[1] == 'X')
                             ? 16
                             : 10;
        const auto offset = std::strtoull(value.c_str(), &end, base);
        if (errno == ERANGE || end == value.c_str() || *end != '\0' ||
            offset > std::numeric_limits<uintptr_t>::max() - imageBase) {
            return false;
        }
        loaded.push_back(offset == 0 ? 0 : imageBase + static_cast<uintptr_t>(offset));
    }
    if (input.bad() || loaded.empty()) {
        return false;
    }
    *addresses = std::move(loaded);
    return true;
}

uintptr_t ResolveAddress(void* context, const char* table, uint32_t id)
{
    const auto* host = static_cast<const LazyJITHostContext*>(context);
    if (!host) {
        return 0;
    }

    const char* tableName = table && *table ? table : host->defaultOffsetTable;
    if (!tableName || !*tableName) {
        return 0;
    }

    const auto found = host->offsetTables.find(tableName);
    return found != host->offsetTables.end() && id < found->second.size()
               ? found->second[id]
               : 0;
}

uint32_t InstallHook(void* context, uintptr_t target,
                     uintptr_t replacement, uintptr_t* original)
{
    const auto* host = static_cast<const LazyJITHostContext*>(context);
    if (!host || !host->installArm64Hook || !target || !replacement) {
        std::fprintf(stderr, "Lazy JIT ARM64 hook installer is unavailable\n");
        return 0;
    }

    return host->installArm64Hook(host->hookContext, target, replacement, original);
}

uint32_t ReadMemory(void* context, uintptr_t address, void* destination, size_t size)
{
    (void)context;
    if (!address || !destination || size == 0 ||
        size > static_cast<size_t>(std::numeric_limits<ssize_t>::max()) ||
        size > std::numeric_limits<uintptr_t>::max() - address) {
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
    if (!address || !source || size == 0 ||
        size > static_cast<size_t>(std::numeric_limits<ssize_t>::max()) ||
        size > std::numeric_limits<uintptr_t>::max() - address) {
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
#if defined(__ANDROID__)
    __android_log_write(priority, host && host->logTag ? host->logTag : "LazyJIT",
                        message ? message : "");
#else
    std::fprintf(
        stderr, "[%s:%d] %s\n",
        host && host->logTag ? host->logTag : "LazyJIT",
        priority, message ? message : "");
#endif
}

template <typename Function>
Function ResolveSymbol(void* library, const char* name)
{
    return reinterpret_cast<Function>(dlsym(library, name));
}

bool ParseRuntimeVersion(const char* text, uint32_t* runtimeVersion)
{
    if (!text || !*text || !runtimeVersion || *text == '-') {
        return false;
    }
    errno = 0;
    char* end = nullptr;
    const auto parsed = std::strtoul(text, &end, 0);
    if (errno == ERANGE || end == text || *end != '\0' ||
        parsed > std::numeric_limits<uint32_t>::max()) {
        return false;
    }
    *runtimeVersion = static_cast<uint32_t>(parsed);
    return true;
}

}

int main(int argc, char** argv)
{
    if (argc != 5) {
        std::fprintf(stderr,
            "Usage: %s <plugin-directory> <runtime-version> <module-name> <offset-file>\n",
            argc > 0 ? argv[0] : "LazyJITHost");
        return 2;
    }
    const char* pluginDirectory = argv[1];
    const char* targetModule = argv[3];
    const char* offsetTableName = targetModule;
    uint32_t runtimeVersion = 0;
    if (!ParseRuntimeVersion(argv[2], &runtimeVersion) || runtimeVersion == 0) {
        std::fprintf(stderr, "Invalid runtime version: %s\n", argv[2]);
        return 2;
    }

    LazyJITHostContext host{
        .imageBase = FindModuleBase(targetModule),
        .defaultOffsetTable = targetModule,
        .logTag = "LazyJITHost",
        .installArm64Hook = ResolveSymbol<LazyJITHookInstaller>(
            RTLD_DEFAULT, "LazyJIT_InstallArm64Hook"),
        .hookContext = nullptr,
        .offsetTables = {}
    };
    if (host.imageBase == 0) {
        std::fprintf(stderr, "Unable to find loaded ELF module containing %s\n", targetModule);
        return 1;
    }

    void* commonLib = dlopen("libCommonLibSSE.so", RTLD_LAZY | RTLD_LOCAL);
    if (!commonLib) {
        std::fprintf(stderr, "dlopen(libCommonLibSSE.so): %s\n", dlerror());
        return 1;
    }

    auto initialize = ResolveSymbol<int32_t (*)(const CommonLibHostConfig*)>(
        commonLib, "CommonLib_Initialize");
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

    const CommonLibHostConfig config{
        .abi_version = COMMONLIB_ABI_VERSION,
        .host_name = "Lazy JIT Android APK",
        .host_context = &host,
        .callbacks = &callbacks,
        .plugin_directory = pluginDirectory,
        .runtime_version = runtimeVersion
    };

    std::vector<uintptr_t> addresses;
    if (!LoadOffsetTable(argv[4], host.imageBase, &addresses)) {
        std::fprintf(stderr, "Unable to load offset table: %s\n", argv[4]);
        dlclose(commonLib);
        return 1;
    }
    host.offsetTables.emplace(offsetTableName, addresses);

    // Register offsets before initialization: plugin SKSEPlugin_Load may resolve them immediately.
    if (registerOffsetTable(offsetTableName, addresses.data(), addresses.size()) != 0) {
        dlclose(commonLib);
        return 1;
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
