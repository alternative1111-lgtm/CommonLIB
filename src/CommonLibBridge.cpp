#include "PCH.h"
#include "CommonLibBridge.h"
#include "RE/Platform/Platform.h"

namespace {
CommonLibHostConfig g_host{};
bool g_initialized = false;
std::unordered_map<std::string, std::vector<std::uintptr_t>> g_offsetTables;
std::mutex g_mutex;

void Log(int priority, const char* message)
{
    if (g_initialized && g_host.callbacks && g_host.callbacks->on_log) {
        g_host.callbacks->on_log(g_host.host_context, priority, message);
    }
    RE::Platform::LogMessage(priority, "CommonLibSSE", message);
}
}

extern "C" {

std::int32_t CommonLib_Initialize(const CommonLibHostConfig* config)
{
    if (!config || config->abi_version != 1) {
        return -1;
    }
    std::lock_guard lock(g_mutex);
    g_host = *config;
    g_initialized = true;
    Log(ANDROID_LOG_INFO, "CommonLibSSE bridge initialized");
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
    g_offsetTables[table].assign(entries, entries + count);
    return 0;
}

std::int32_t CommonLib_DispatchEvent(std::uint32_t event_type,
                                     const void* payload,
                                     std::size_t payload_size)
{
    if (!g_initialized) {
        return -2;
    }
    (void)payload;
    (void)payload_size;
    const std::string message = "Event " + std::to_string(event_type);
    Log(ANDROID_LOG_DEBUG, message.c_str());
    return 0;
}

void CommonLib_Shutdown(void)
{
    std::lock_guard lock(g_mutex);
    g_offsetTables.clear();
    g_initialized = false;
    g_host = {};
}

std::uintptr_t CommonLibBridgeResolveOffset(const char* table, std::uint32_t id)
{
    std::lock_guard lock(g_mutex);
    if (!table) {
        return 0;
    }
    const auto found = g_offsetTables.find(table);
    if (found == g_offsetTables.end() || id >= found->second.size()) {
        return 0;
    }
    return found->second[id];
}

}
