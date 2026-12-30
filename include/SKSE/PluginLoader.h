#pragma once

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#if defined(__GNUC__)
#define SKSE_API __attribute__((visibility("default")))
#else
#define SKSE_API
#endif

namespace SKSE {

/// Opaque identifier assigned by the CommonLibSSE Android plugin loader.
using PluginHandle = std::uint32_t;
inline constexpr PluginHandle kInvalidPluginHandle = UINT32_MAX;

/// Version metadata exported as the data object `SKSEPlugin_Version`.
struct PluginVersionData {
    /// Version of this metadata structure; this loader accepts version 1.
    std::uint32_t dataVersion{ 1 };
    /// Plugin's own version number.
    std::uint32_t pluginVersion{ 0 };
    /// Null-terminated plugin name.
    char pluginName[256]{};
    /// Null-terminated author name.
    char author[256]{};
    /// Null-terminated support email.
    char supportEmail[252]{};
    /// Reserved metadata flags retained for the SKSE version-data layout.
    std::uint8_t flags1{ 0 };
    std::uint8_t padding2{ 0 };
    std::uint16_t padding3{ 0 };
    /// Address-library, signature-scan, and structure compatibility flags.
    std::uint8_t flags2{ 0 };
    std::uint8_t padding5{ 0 };
    std::uint16_t padding6{ 0 };
    /// Compatible runtime version entries, terminated by zero.
    std::uint32_t compatibleVersions[16]{};
    /// Minimum required loader version.
    std::uint32_t minimumLoaderVersion{ 0 };
};
static_assert(offsetof(PluginVersionData, pluginName) == 0x008);
static_assert(offsetof(PluginVersionData, compatibleVersions) == 0x30C);
static_assert(sizeof(PluginVersionData) == 0x350);

/// Information populated by a legacy `SKSEPlugin_Query` export.
struct PluginInfo {
    /// Plugin info structure revision; currently 1.
    std::uint32_t infoVersion{ 1 };
    /// Null-terminated plugin name.
    const char* name{ nullptr };
    /// Plugin's own version number.
    std::uint32_t version{ 0 };
};

/// Runtime information provided by the host to a plugin's `SKSEPlugin_Query` export.
struct QueryInterface {
    /// CommonLibSSE Android loader version.
    std::uint32_t skseVersion{ 1 };
    /// Target SkyrimSE.exe runtime version supplied by the host.
    std::uint32_t runtimeVersion{ 0 };
    /// Editor version, currently unspecified by the Android host.
    std::uint32_t editorVersion{ 0 };
    /// Whether this host is an editor process.
    bool isEditor{ false };
};

/// A message delivered to a registered SKSE plugin listener.
struct Message {
    /// Sender name for this dispatch.
    const char* sender;
    /// Lifecycle or host-defined message identifier.
    std::uint32_t type;
    /// Payload size in bytes.
    std::uint32_t dataLen;
    /// Synchronously valid payload pointer.
    void* data;
};

/// Messaging callback signature shared with loaded plugins.
using EventCallback = void (*)(Message* message);

/// SKSE-compatible lifecycle messages broadcast by the host.
enum MessageType : std::uint32_t {
    /// Sent after plugins are loaded.
    kPostLoad = 0,
    /// Sent after the post-load phase.
    kPostPostLoad,
    /// Sent before a save is loaded.
    kPreLoadGame,
    /// Sent after a save is loaded.
    kPostLoadGame,
    /// Sent when the game is saved.
    kSaveGame,
    /// Sent when a save is deleted.
    kDeleteGame,
    /// Sent after input initialization.
    kInputLoaded,
    /// Sent after a new game begins.
    kNewGame,
    /// Sent after game data is loaded.
    kDataLoaded,
    /// Number of built-in lifecycle message identifiers.
    kTotal
};

/// Registers listeners and dispatches messages to loaded plugins.
class SKSE_API MessagingInterface {
public:
    /// Register a callback for messages from `sender`, or all senders when null.
    bool RegisterListener(PluginHandle listener, const char* sender, EventCallback callback) const;

    /// Broadcast a message, optionally restricting delivery to a plugin name.
    std::size_t Dispatch(const char* sender, std::uint32_t type, void* data,
                         std::uint32_t dataLength, const char* receiver = nullptr) const;

private:
    struct Listener {
        PluginHandle handle;
        std::string sender;
        EventCallback callback;
    };

    void RemoveListeners(PluginHandle handle);
    std::string PluginName(PluginHandle handle) const;

    mutable std::mutex listenersMutex;
    mutable std::recursive_mutex dispatchMutex;
    mutable std::vector<Listener> listeners;
    mutable std::vector<std::pair<PluginHandle, std::string>> pluginNames;

    friend class PluginLoader;
};

/// Load-time API passed to `SKSEPlugin_Load`; its layout is owned by this runtime.
struct LoadInterface {
    /// Interface revision for compatibility checks.
    std::uint32_t version;
    /// Unique handle assigned to the plugin being loaded.
    PluginHandle pluginHandle;
    /// Shared messaging interface for this runtime.
    const MessagingInterface* messaging;

    /// Return the current plugin's handle.
    PluginHandle GetPluginHandle() const noexcept { return pluginHandle; }

    /// Return the runtime messaging interface.
    const MessagingInterface* GetMessagingInterface() const noexcept { return messaging; }
};

/// Scans, loads, dispatches to, and unloads native SKSE plugins.
class PluginLoader {
public:
    /// Load `.so` files from the configured directory or the default Skyrim data path.
    std::size_t LoadPlugins(std::string_view directory = {}, std::uint32_t runtimeVersion = 0);

    /// Unregister and close all currently loaded plugins.
    void UnloadPlugins();

    /// Broadcast a host event to registered plugin listeners.
    std::size_t Dispatch(std::uint32_t type, const void* data, std::size_t dataLength);

    /// Return the process-wide plugin loader.
    static PluginLoader& GetSingleton();

private:
    struct LoadedPlugin {
        void* library;
        PluginHandle handle;
        std::string name;
        std::string path;
    };

    MessagingInterface messaging;
    mutable std::mutex pluginsMutex;
    std::mutex loadMutex;
    std::uint32_t runtimeVersion{ 0 };
    std::vector<LoadedPlugin> plugins;
    PluginHandle nextHandle{ 1 };
};

}

#undef SKSE_API
