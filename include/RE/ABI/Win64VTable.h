#pragma once

#include <cstddef>
#include <type_traits>

namespace RE::ABI {

/// Retrieve a raw Windows x64 MSVC vtable slot without invoking it.
///
/// The object must have a verified Windows x64 layout and the slot must be
/// valid for its primary vtable. This does not translate MSVC layouts to the
/// Android Itanium ABI.
template<class FunctionPointer>
[[nodiscard]] FunctionPointer GetWin64VTableSlot(void* object, std::size_t slot) noexcept
{
    static_assert(std::is_pointer_v<FunctionPointer>);
    static_assert(std::is_function_v<std::remove_pointer_t<FunctionPointer>>);
    if (!object) {
        return nullptr;
    }

    auto** table = *reinterpret_cast<void***>(object);
    return table ? reinterpret_cast<FunctionPointer>(table[slot]) : nullptr;
}

}

/// TODO(ABI): Calls through MSVC virtual slots require an audited Lazy JIT thunk on Itanium ABI.
