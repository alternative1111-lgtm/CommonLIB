#pragma once

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

#define COMMONLIB_API __attribute__((visibility("default")))
#define COMMONLIB_ABI_VERSION 2

/// Host-neutral SKSE lifecycle messages accepted by CommonLib_DispatchEvent.
typedef enum CommonLibEventType {
    COMMONLIB_EVENT_POST_LOAD = 0,
    COMMONLIB_EVENT_POST_POST_LOAD,
    COMMONLIB_EVENT_PRE_LOAD_GAME,
    COMMONLIB_EVENT_POST_LOAD_GAME,
    COMMONLIB_EVENT_SAVE_GAME,
    COMMONLIB_EVENT_DELETE_GAME,
    COMMONLIB_EVENT_INPUT_LOADED,
    COMMONLIB_EVENT_NEW_GAME,
    COMMONLIB_EVENT_DATA_LOADED
} CommonLibEventType;

/// ABI callbacks supplied by the external Android host loader.
typedef struct CommonLibHostCallbacks {
    /// Resolve a symbol/table ID to an absolute address.
    uintptr_t (*resolve_address)(void* context, const char* table, uint32_t id);
    /// Install a hook and optionally return the original stub address.
    uint32_t (*install_hook)(void* context, uintptr_t target,
                                  uintptr_t replacement, uintptr_t* original);
    /// Copy memory from the target process.
    uint32_t (*read_memory)(void* context, uintptr_t address, void* destination, size_t size);
    /// Copy memory into the target process.
    uint32_t (*write_memory)(void* context, uintptr_t address, const void* source, size_t size);
    /// Emit a host log line.
    void (*on_log)(void* context, int priority, const char* message);
} CommonLibHostCallbacks;

/// One-time host configuration passed during initialization.
typedef struct CommonLibHostConfig {
    /// Incremented whenever this ABI layout changes.
    uint32_t abi_version;
    /// Stable display name for diagnostics.
    const char* host_name;
    /// Host-owned opaque value passed to every callback.
    void* host_context;
    /// Pointer to the callback table; the host owns its lifetime.
    const CommonLibHostCallbacks* callbacks;
    /// Plugin directory selected by the host; null or empty uses the default path.
    const char* plugin_directory;
    /// Host-provided target SkyrimSE.exe runtime version (for example 0x01000640 for 1.6.640).
    uint32_t runtime_version;
} CommonLibHostConfig;

/// Initialize CommonLibSSE and retain host callbacks.
COMMONLIB_API int32_t CommonLib_Initialize(const CommonLibHostConfig* config);

/// Select the plugin directory before initialization; null or empty uses the default path.
COMMONLIB_API int32_t CommonLib_SetPluginDirectory(const char* directory);

/// Register an offset table used by REL::ID; entries are table[id].
COMMONLIB_API int32_t CommonLib_RegisterOffsetTable(const char* table,
                                                         const uintptr_t* entries,
                                                         size_t count);

/// Dispatch a host-neutral event into the CommonLibSSE event system.
COMMONLIB_API int32_t CommonLib_DispatchEvent(uint32_t event_type,
                                                   const void* payload,
                                                   size_t payload_size);

/// Release callbacks and dispatchers held by CommonLibSSE.
COMMONLIB_API void CommonLib_Shutdown(void);

/// Internal C ABI used by REL::ID and linked plugins to resolve registered offsets.
COMMONLIB_API uintptr_t CommonLibBridgeResolveOffset(const char* table, uint32_t id);

#if defined(__cplusplus)
}
#endif

#undef COMMONLIB_API
