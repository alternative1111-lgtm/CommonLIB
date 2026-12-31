#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace RE::ABI {

/// Integer/pointer arguments in the AArch64 procedure-call standard.
struct AArch64IntegerArguments {
    std::uintptr_t x0{ 0 };
    std::uintptr_t x1{ 0 };
    std::uintptr_t x2{ 0 };
    std::uintptr_t x3{ 0 };
};

/// First four integer/pointer arguments in the Windows x64 calling convention.
struct Win64IntegerArguments {
    std::uintptr_t rcx{ 0 };
    std::uintptr_t rdx{ 0 };
    std::uintptr_t r8{ 0 };
    std::uintptr_t r9{ 0 };
};

/// Translate the first four integer/pointer arguments between the ABI register sets.
[[nodiscard]] constexpr Win64IntegerArguments ToWin64Arguments(
    const AArch64IntegerArguments& arguments) noexcept
{
    return { arguments.x0, arguments.x1, arguments.x2, arguments.x3 };
}

[[nodiscard]] constexpr AArch64IntegerArguments ToAArch64Arguments(
    const Win64IntegerArguments& arguments) noexcept
{
    return { arguments.rcx, arguments.rdx, arguments.r8, arguments.r9 };
}

/// Result-register mapping for integer/pointer return values.
[[nodiscard]] constexpr std::uintptr_t ToAArch64Return(std::uintptr_t win64Rax) noexcept
{
    return win64Rax;
}

/// Host-provided bridge into the JIT's Windows x64 execution environment.
///
/// The callback must marshal RCX/RDX/R8/R9 and the return value according to
/// the JIT contract. Floating-point, vector, variadic, and stack arguments need
/// signature-specific support and are not represented by this integer-only API.
using Win64CallThunk = bool (*)(void* context, std::uintptr_t target,
                                const Win64IntegerArguments* arguments,
                                std::uintptr_t* result);

/// Retrieve a raw Windows x64 MSVC vtable slot without invoking it.
///
/// The object and its primary vtable must be readable in the current process;
/// `slotCount` must come from verified metadata for this exact vtable. This does
/// not translate MSVC layouts to the Android Itanium ABI.
template<class FunctionPointer>
[[nodiscard]] FunctionPointer GetWin64VTableSlot(void* object, std::size_t slot,
                                                  std::size_t slotCount) noexcept
{
    static_assert(std::is_pointer_v<FunctionPointer>);
    static_assert(std::is_function_v<std::remove_pointer_t<FunctionPointer>>);
    if (!object || slot >= slotCount) {
        return nullptr;
    }

    auto** table = *reinterpret_cast<void***>(object);
    return table ? reinterpret_cast<FunctionPointer>(table[slot]) : nullptr;
}

/// Invoke a verified raw MSVC slot through the host's Win64-to-JIT call thunk.
template<class FunctionPointer>
[[nodiscard]] bool CallWin64VTableSlot(void* object, std::size_t slot,
                                       std::size_t slotCount,
                                       const AArch64IntegerArguments& arguments,
                                       Win64CallThunk thunk, void* context,
                                       std::uintptr_t* result) noexcept
{
    const auto target = GetWin64VTableSlot<FunctionPointer>(object, slot, slotCount);
    if (!target || !thunk || !result) {
        return false;
    }

    const auto win64Arguments = ToWin64Arguments(arguments);
    std::uintptr_t win64Result = 0;
    if (!thunk(context, reinterpret_cast<std::uintptr_t>(target),
                &win64Arguments, &win64Result)) {
        return false;
    }
    *result = ToAArch64Return(win64Result);
    return true;
}

}
