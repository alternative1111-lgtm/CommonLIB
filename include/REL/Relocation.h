#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include "REL/ID.h"

namespace REL {

namespace detail {

template<class>
struct MemberFunctionPointer;

template<class Return, class Class, class... Args>
struct MemberFunctionPointer<Return (Class::*)(Args...)> {
    using Function = Return (*)(Class*, Args...);
};

template<class Return, class Class, class... Args>
struct MemberFunctionPointer<Return (Class::*)(Args...) const> {
    using Function = Return (*)(const Class*, Args...);
};

template<class Return, class Class, class... Args>
struct MemberFunctionPointer<Return (Class::*)(Args...) noexcept> {
    using Function = Return (*)(Class*, Args...) noexcept;
};

template<class Return, class Class, class... Args>
struct MemberFunctionPointer<Return (Class::*)(Args...) const noexcept> {
    using Function = Return (*)(const Class*, Args...) noexcept;
};

}

/// A type-safe wrapper around an engine-relative address or offset ID.
template<class T>
class Relocation {
public:
    using pointer_type = std::conditional_t<std::is_pointer_v<T>, T, T*>;

    /// Construct a relocation from an absolute engine address.
    constexpr explicit Relocation(std::uintptr_t address) noexcept : address(address) {}

    /// Construct a relocation from an offset table ID.
    constexpr explicit Relocation(const REL::ID& id) noexcept : address(id.address()) {}

    /// Return the absolute address as a pointer.
    pointer_type get() const noexcept
    {
        return reinterpret_cast<pointer_type>(address);
    }

    /// Implicit pointer conversion for direct use.
    operator pointer_type() const noexcept
    {
        return get();
    }

    /// Dereference the relocated storage value or object.
    decltype(auto) operator*() const noexcept
    {
        return *get();
    }

    /// Access members of the relocated object.
    auto operator->() const noexcept
        requires(std::is_pointer_v<pointer_type>)
    {
        return get();
    }

    /// Invoke a relocated function, converting member-function pointers to the ARM64 call ABI.
    template<class... Args>
    decltype(auto) operator()(Args&&... args) const
    {
        if constexpr (std::is_member_function_pointer_v<T>) {
            using Function = typename detail::MemberFunctionPointer<T>::Function;
            auto function = reinterpret_cast<Function>(address);
            return function(std::forward<Args>(args)...);
        } else {
            auto function = reinterpret_cast<T>(address);
            return std::invoke(function, std::forward<Args>(args)...);
        }
    }

private:
    std::uintptr_t address;
};

}
