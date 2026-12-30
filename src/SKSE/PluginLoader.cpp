#include "PCH.h"

#include "RE/Platform/Platform.h"
#include "SKSE/PluginLoader.h"

#include <algorithm>
#include <filesystem>
#include <limits>

namespace SKSE {
namespace {

using PluginLoad = bool (*)(const LoadInterface*);
using PluginQuery = bool (*)(const QueryInterface*, PluginInfo*);

void LogPlugin(int priority, const std::string& message)
{
    RE::Platform::LogMessage(priority, "CommonLibSSE", message.c_str());
}

bool ValidName(const char* name, std::size_t capacity)
{
    return name && std::memchr(name, '\0', capacity) != nullptr && name[0] != '\0';
}

bool SupportsRuntime(const PluginVersionData& version, std::uint32_t runtimeVersion)
{
    if (runtimeVersion == 0) {
        return true;
    }

    for (const auto compatibleVersion : version.compatibleVersions) {
        if (compatibleVersion == 0) {
            break;
        }
        if (compatibleVersion == runtimeVersion) {
            return true;
        }
    }
    return false;
}

}

bool MessagingInterface::RegisterListener(PluginHandle listener, const char* sender,
                                          EventCallback callback) const
{
    if (listener == kInvalidPluginHandle || !callback) {
        return false;
    }

    std::lock_guard lock(listenersMutex);
    const auto duplicate = std::find_if(listeners.begin(), listeners.end(),
        [listener, sender, callback](const Listener& item) {
            return item.handle == listener && item.callback == callback &&
                   item.sender == (sender ? sender : "");
        });
    if (duplicate != listeners.end()) {
        return false;
    }
    listeners.push_back({ listener, sender ? sender : "", callback });
    return true;
}

std::size_t MessagingInterface::Dispatch(const char* sender, std::uint32_t type, void* data,
                                         std::uint32_t dataLength, const char* receiver) const
{
    const std::string messageSender = sender ? sender : "";
    std::lock_guard dispatchLock(dispatchMutex);

    std::vector<Listener> callbackSnapshot;
    std::vector<std::pair<PluginHandle, std::string>> namesSnapshot;
    {
        std::lock_guard listenersLock(listenersMutex);
        callbackSnapshot = listeners;
        namesSnapshot = pluginNames;
    }

    Message message{ messageSender.c_str(), type, dataLength, data };
    std::size_t dispatched = 0;
    for (const auto& listener : callbackSnapshot) {
        if (!listener.sender.empty() && listener.sender != messageSender) {
            continue;
        }
        if (receiver) {
            const auto name = std::find_if(namesSnapshot.begin(), namesSnapshot.end(),
                [&listener](const auto& item) { return item.first == listener.handle; });
            if (name == namesSnapshot.end() || name->second != receiver) {
                continue;
            }
        }
        listener.callback(&message);
        ++dispatched;
    }
    return dispatched;
}

void MessagingInterface::RemoveListeners(PluginHandle handle)
{
    std::lock_guard lock(listenersMutex);
    std::erase_if(listeners, [handle](const Listener& listener) { return listener.handle == handle; });
    std::erase_if(pluginNames, [handle](const auto& entry) { return entry.first == handle; });
}

std::string MessagingInterface::PluginName(PluginHandle handle) const
{
    std::lock_guard lock(listenersMutex);
    const auto found = std::find_if(pluginNames.begin(), pluginNames.end(),
        [handle](const auto& entry) { return entry.first == handle; });
    return found == pluginNames.end() ? std::string{} : found->second;
}

PluginLoader& PluginLoader::GetSingleton()
{
    static PluginLoader loader;
    return loader;
}

std::size_t PluginLoader::LoadPlugins(std::string_view directory, std::uint32_t runtimeVersion)
{
    std::lock_guard loadLock(loadMutex);

    std::string path;
    if (directory.empty()) {
        path = RE::Platform::GetDocumentsDirectory() + "/SKSE/Plugins";
    } else {
        path.assign(directory);
    }

    std::error_code error;
    const std::filesystem::path pluginDirectory(path);
    if (!std::filesystem::is_directory(pluginDirectory, error)) {
        if (error) {
            LogPlugin(ANDROID_LOG_ERROR, "Cannot scan plugin directory " + path + ": " + error.message());
        } else {
            LogPlugin(ANDROID_LOG_INFO, "Plugin directory does not exist: " + path);
        }
        return 0;
    }

    std::vector<std::filesystem::path> candidates;
    std::filesystem::directory_iterator iterator(pluginDirectory, error);
    const std::filesystem::directory_iterator end;
    while (!error && iterator != end) {
        const auto& entry = *iterator;
        std::error_code entryError;
        if (entry.is_regular_file(entryError) && !entryError && entry.path().extension() == ".so") {
            candidates.push_back(entry.path());
        }
        iterator.increment(error);
    }
    if (error) {
        LogPlugin(ANDROID_LOG_ERROR, "Error scanning plugin directory " + path + ": " + error.message());
        return 0;
    }
    std::sort(candidates.begin(), candidates.end());

    std::size_t loadedCount = 0;
    for (const auto& candidate : candidates) {
        const std::string pluginPath = candidate.lexically_normal().string();
        {
            std::lock_guard lock(pluginsMutex);
            if (std::any_of(plugins.begin(), plugins.end(), [&pluginPath](const LoadedPlugin& plugin) {
                    return plugin.path == pluginPath;
                })) {
                continue;
            }
        }

        void* library = RE::Platform::LoadSystemLibrary(pluginPath.c_str());
        if (!library) {
            LogPlugin(ANDROID_LOG_ERROR, "Unable to load plugin: " + pluginPath);
            continue;
        }

        PluginInfo info{};
        bool metadataValid = false;
        bool runtimeCompatible = true;
        if (const auto* version = static_cast<const PluginVersionData*>(
                RE::Platform::GetLibrarySymbol(library, "SKSEPlugin_Version"))) {
            metadataValid = version->dataVersion == 1 && version->pluginVersion != 0 &&
                            ValidName(version->pluginName, sizeof(version->pluginName));
            if (metadataValid) {
                info.name = version->pluginName;
                info.version = version->pluginVersion;
                runtimeCompatible = SupportsRuntime(*version, runtimeVersion);
            }
        }
        if (!metadataValid) {
            const auto query = reinterpret_cast<PluginQuery>(
                RE::Platform::GetLibrarySymbol(library, "SKSEPlugin_Query"));
            if (query) {
                const QueryInterface queryInterface{ 1, runtimeVersion, 0, false };
                info = {};
                metadataValid = query(&queryInterface, &info) && info.infoVersion == 1 &&
                                info.version != 0 && info.name && info.name[0] != '\0';
            }
        }

        if (metadataValid && !runtimeCompatible) {
            LogPlugin(ANDROID_LOG_ERROR, "Plugin does not support runtime version " +
                std::to_string(runtimeVersion) + ": " + pluginPath);
            RE::Platform::FreeSystemLibrary(library);
            continue;
        }

        const auto load = reinterpret_cast<PluginLoad>(
            RE::Platform::GetLibrarySymbol(library, "SKSEPlugin_Load"));
        if (!metadataValid || !load) {
            LogPlugin(ANDROID_LOG_ERROR, "Plugin is missing valid version/query/load exports: " + pluginPath);
            RE::Platform::FreeSystemLibrary(library);
            continue;
        }

        PluginHandle handle;
        {
            std::lock_guard lock(pluginsMutex);
            handle = nextHandle++;
            if (handle == kInvalidPluginHandle) {
                handle = nextHandle++;
            }
        }

        const std::string pluginName(info.name);
        {
            std::lock_guard lock(messaging.listenersMutex);
            messaging.pluginNames.emplace_back(handle, pluginName);
        }
        const LoadInterface loadInterface{ 1, handle, &messaging };
        if (!load(&loadInterface)) {
            messaging.RemoveListeners(handle);
            LogPlugin(ANDROID_LOG_ERROR, "Plugin rejected load: " + pluginName);
            RE::Platform::FreeSystemLibrary(library);
            continue;
        }

        {
            std::lock_guard lock(pluginsMutex);
            plugins.push_back({ library, handle, pluginName, pluginPath });
        }
        ++loadedCount;
        LogPlugin(ANDROID_LOG_INFO, "Loaded plugin: " + pluginName);
    }
    return loadedCount;
}

void PluginLoader::UnloadPlugins()
{
    std::lock_guard dispatchLock(messaging.dispatchMutex);
    std::vector<LoadedPlugin> toUnload;
    {
        std::lock_guard lock(pluginsMutex);
        toUnload.swap(plugins);
    }

    for (const auto& plugin : toUnload) {
        messaging.RemoveListeners(plugin.handle);
        RE::Platform::FreeSystemLibrary(plugin.library);
        LogPlugin(ANDROID_LOG_INFO, "Unloaded plugin: " + plugin.name);
    }
}

std::size_t PluginLoader::Dispatch(std::uint32_t type, const void* data, std::size_t dataLength)
{
    if (dataLength > std::numeric_limits<std::uint32_t>::max() || (!data && dataLength != 0)) {
        return 0;
    }
    return messaging.Dispatch("CommonLibSSE", type, const_cast<void*>(data),
                              static_cast<std::uint32_t>(dataLength));
}

}
