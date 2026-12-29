#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

extern "C" std::uintptr_t CommonLibBridgeResolveOffset(const char* table, std::uint32_t id);

namespace REL {

/// Stable offset-table identifier with an optional table name.
class ID {
public:
    /// Construct an ID within the default offset table.
    constexpr explicit ID(std::uint32_t id) noexcept : table(nullptr), id(id) {}

    /// Construct an ID within a named offset table.
    constexpr ID(std::string_view table, std::uint32_t id) noexcept
        : table(table.data()), id(id) {}

    /// Resolve this ID through the external host bridge.
    std::uintptr_t address() const noexcept
    {
        return ::CommonLibBridgeResolveOffset(table, id);
    }

private:
    const char* table;
    std::uint32_t id;
};

}
