#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace SKSE {

/// Small ARM64 trampoline allocator backed by executable memory supplied by the host.
class Trampoline {
public:
    /// Create a trampoline with a fixed byte capacity.
    explicit Trampoline(std::size_t capacity = 4096) : bytes(capacity) {}

    /// Allocate one or more aligned bytes from the trampoline.
    void* Allocate(std::size_t size, std::size_t alignment = 16)
    {
        const auto aligned = (offset + alignment - 1) & ~(alignment - 1);
        if (aligned + size > bytes.size()) {
            return nullptr;
        }
        offset = aligned + size;
        return bytes.data() + aligned;
    }

private:
    std::vector<std::byte> bytes;
    std::size_t offset = 0;
};

}
