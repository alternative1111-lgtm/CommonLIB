#pragma once

#include <cstddef>
#include <cstdint>
#include "REL/ID.h"

namespace REL {

/// A type-safe wrapper around an engine-relative address or offset ID.
template<class T>
class Relocation {
public:
    /// Construct a relocation from an absolute engine address.
    constexpr explicit Relocation(std::uintptr_t address) noexcept : address(address) {}

    /// Construct a relocation from an offset table ID.
    constexpr explicit Relocation(const REL::ID& id) noexcept : address(id.address()) {}

    /// Return the absolute address as a pointer.
    T* get() const noexcept
    {
        return reinterpret_cast<T*>(address);
    }

    /// Implicit pointer conversion for direct use.
    operator T*() const noexcept
    {
        return get();
    }

private:
    std::uintptr_t address;
};

}
