#include "PCH.h"
#include "CommonLibBridge.h"
#include "RE/Platform/Platform.h"
#include "SKSE/PluginLoader.h"

namespace {
CommonLibHostConfig g_host{};
CommonLibHostCallbacks g_callbacks{};
std::string g_pluginDirectory;
bool g_initialized = false;
std::unordered_map<std::string, std::vector<std::uintptr_t>> g_offsetTables;
std::mutex g_mutex;

void Log(int priority, const char* message)
{
    CommonLibHostCallbacks callbacks{};
    void* context = nullptr;
    {
        std::lock_guard lock(g_mutex);
        if (g_initialized) {
            callbacks = g_callbacks;
            context = g_host.host_context;
        }
    }
    if (callbacks.on_log) {
        callbacks.on_log(context, priority, message);
    }
    RE::Platform::LogMessage(priority, "CommonLibSSE", message);
}
}

extern "C" {

std::int32_t CommonLib_Initialize(const CommonLibHostConfig* config)
{
    if (!config || config->abi_version != COMMONLIB_ABI_VERSION) {
        return -1;
    }
    std::string pluginDirectory;
    {
        std::lock_guard lock(g_mutex);
        if (g_initialized) {
            return -3;
        }
        g_host = *config;
        g_callbacks = config->callbacks ? *config->callbacks : CommonLibHostCallbacks{};
        g_host.callbacks = config->callbacks ? &g_callbacks : nullptr;
        if (config->plugin_directory && config->plugin_directory[0] != '\0') {
            g_pluginDirectory = config->plugin_directory;
        }
        g_initialized = true;
        pluginDirectory = g_pluginDirectory;
    }
    Log(ANDROID_LOG_INFO, "CommonLibSSE bridge initialized");
    const auto loaded = SKSE::PluginLoader::GetSingleton().LoadPlugins(
        pluginDirectory, config->runtime_version);
    Log(ANDROID_LOG_INFO, ("Loaded " + std::to_string(loaded) + " SKSE plugin(s)").c_str());
    return 0;
}

std::int32_t CommonLib_SetPluginDirectory(const char* directory)
{
    std::lock_guard lock(g_mutex);
    if (g_initialized) {
        return -3;
    }
    g_pluginDirectory = directory ? directory : "";
    return 0;
}

std::int32_t CommonLib_RegisterOffsetTable(const char* table,
                                            const std::uintptr_t* entries,
                                            std::size_t count)
{
    if (!table || (!entries && count != 0)) {
        return -1;
    }
    std::lock_guard lock(g_mutex);
    auto& values = g_offsetTables[table];
    if (count == 0) {
        values.clear();
    } else {
        values.assign(entries, entries + count);
    }
    return 0;
}

std::int32_t CommonLib_DispatchEvent(std::uint32_t event_type,
                                     const void* payload,
                                     std::size_t payload_size)
{
    if ((!payload && payload_size != 0) || payload_size > std::numeric_limits<std::uint32_t>::max()) {
        return -1;
    }
    {
        std::lock_guard lock(g_mutex);
        if (!g_initialized) {
            return -2;
        }
    }
    if (SKSE::PluginLoader::GetSingleton().Dispatch(event_type, payload, payload_size) == 0) {
        const std::string message = "Dispatched event " + std::to_string(event_type) + " to no listeners";
        Log(ANDROID_LOG_DEBUG, message.c_str());
    } else {
        const std::string message = "Dispatched event " + std::to_string(event_type);
        Log(ANDROID_LOG_DEBUG, message.c_str());
    }
    return 0;
}

void CommonLib_Shutdown(void)
{
    SKSE::PluginLoader::GetSingleton().UnloadPlugins();
    std::lock_guard lock(g_mutex);
    g_offsetTables.clear();
    g_initialized = false;
    g_pluginDirectory.clear();
    g_callbacks = {};
    g_host = {};
}

std::uintptr_t CommonLibBridgeResolveOffset(const char* table, std::uint32_t id)
{
    CommonLibHostCallbacks callbacks{};
    void* context = nullptr;
    {
        std::lock_guard lock(g_mutex);
        if (g_initialized) {
            callbacks = g_callbacks;
            context = g_host.host_context;
        }
    }
    if (callbacks.resolve_address) {
        const auto resolved = callbacks.resolve_address(context, table, id);
        if (resolved != 0) {
            return resolved;
        }
    }

    std::lock_guard lock(g_mutex);
    const auto name = table ? table : "";
    const auto found = g_offsetTables.find(name);
    if (found == g_offsetTables.end() || id >= found->second.size()) {
        return 0;
    }
    return found->second[id];
}

}
