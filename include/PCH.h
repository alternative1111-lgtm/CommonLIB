#pragma once

/// Central precompiled-header candidate for CommonLibSSE Android builds.
#if defined(__ANDROID__)
#include <android/log.h>
#else
#include <cstdio>
inline constexpr int ANDROID_LOG_DEBUG = 3;
inline constexpr int ANDROID_LOG_INFO = 4;
inline constexpr int ANDROID_LOG_ERROR = 6;
#endif
#include <dlfcn.h>
#include <link.h>
#include <strings.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cmath>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cstdlib>
#include <cstdio>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "REX/W32/BASE.h"

namespace stl {

/// C++20 compatibility concepts not exposed by the NDK r25c libc++ headers.
template<class From, class To>
concept convertible_to = std::is_convertible_v<From, To> &&
    requires(From&& value) { static_cast<To>(std::forward<From>(value)); };

template<class Iterator>
concept input_iterator = std::is_copy_constructible_v<Iterator> &&
    requires(Iterator iterator) {
        *iterator;
        ++iterator;
    };

template<class Iterator>
concept forward_iterator = input_iterator<Iterator> &&
    requires(Iterator iterator) { iterator++; };

template<class Iterator>
using iter_reference_t = decltype(*std::declval<Iterator&>());

template<class Type, class... Args>
concept constructible_from = std::is_constructible_v<Type, Args...> &&
    std::is_destructible_v<Type>;

/// C++20 construct_at replacement for libc++ versions without std::construct_at.
template<class Type, class... Args>
Type* construct_at(Type* location, Args&&... args)
{
    return ::new (static_cast<void*>(location)) Type(std::forward<Args>(args)...);
}

/// NDK r25c libc++ compatibility for missing `<bit>` helpers.
template<class Type>
[[nodiscard]] constexpr bool has_single_bit(Type value) noexcept
{
    static_assert(std::is_integral_v<Type> && std::is_unsigned_v<Type>);
    return value != 0 && (value & (value - 1)) == 0;
}

template<class Type>
[[nodiscard]] constexpr Type bit_ceil(Type value) noexcept
{
    static_assert(std::is_integral_v<Type> && std::is_unsigned_v<Type>);
    if (value <= 1) {
        return 1;
    }
    Type result = 1;
    while (result < value && result <= std::numeric_limits<Type>::max() / 2) {
        result <<= 1;
    }
    return result < value ? 0 : result;
}

template<class Enum>
[[nodiscard]] constexpr std::underlying_type_t<Enum> to_underlying(Enum value) noexcept
{
    return static_cast<std::underlying_type_t<Enum>>(value);
}

/// Compact enum wrapper used by CommonLibSSE's public engine structures.
template<class Enum, class Underlying = std::underlying_type_t<Enum>>
class enumeration {
public:
    using enum_type = Enum;
    using underlying_type = Underlying;

    constexpr enumeration() noexcept = default;
    constexpr enumeration(Enum value) noexcept : value(static_cast<Underlying>(value)) {}
    constexpr enumeration(Underlying value) noexcept : value(value) {}

    [[nodiscard]] constexpr Enum get() const noexcept { return static_cast<Enum>(value); }
    [[nodiscard]] constexpr Underlying underlying() const noexcept { return value; }
    [[nodiscard]] constexpr Enum operator*() const noexcept { return get(); }
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return value != 0; }
    template<class... Values>
    constexpr enumeration& set(Values... values) noexcept
        requires(std::same_as<Values, Enum>&&...)
    {
        value |= (static_cast<Underlying>(values) | ...);
        return *this;
    }
    template<class... Values>
    constexpr enumeration& reset(Values... values) noexcept
        requires(std::same_as<Values, Enum>&&...)
    {
        value &= ~(static_cast<Underlying>(values) | ...);
        return *this;
    }
    template<class... Values>
    [[nodiscard]] constexpr bool any(Values... values) const noexcept
        requires(std::same_as<Values, Enum>&&...)
    {
        return (value & (static_cast<Underlying>(values) | ...)) != 0;
    }
    template<class... Values>
    [[nodiscard]] constexpr bool all(Values... values) const noexcept
        requires(std::same_as<Values, Enum>&&...)
    {
        const auto mask = (static_cast<Underlying>(values) | ...);
        return (value & mask) == mask;
    }
    template<class... Values>
    [[nodiscard]] constexpr bool none(Values... values) const noexcept
        requires(std::same_as<Values, Enum>&&...)
    {
        return !any(values...);
    }
    constexpr enumeration& operator=(Enum rhs) noexcept
    {
        value = static_cast<Underlying>(rhs);
        return *this;
    }

private:
    Underlying value{};
};

template<class Enum, class Underlying>
[[nodiscard]] constexpr enumeration<Enum, Underlying> operator|(
    enumeration<Enum, Underlying> lhs, enumeration<Enum, Underlying> rhs) noexcept
{
    return static_cast<Enum>(lhs.underlying() | rhs.underlying());
}

template<class Enum, class Underlying>
[[nodiscard]] constexpr enumeration<Enum, Underlying> operator&(
    enumeration<Enum, Underlying> lhs, enumeration<Enum, Underlying> rhs) noexcept
{
    return static_cast<Enum>(lhs.underlying() & rhs.underlying());
}

template<class Enum, class Underlying>
constexpr enumeration<Enum, Underlying>& operator|=(
    enumeration<Enum, Underlying>& lhs, Enum rhs) noexcept
{
    lhs = static_cast<Enum>(lhs.underlying() | static_cast<Underlying>(rhs));
    return lhs;
}

/// Scope guard used by upstream RE container implementations.
template<class Function>
class scope_exit {
public:
    explicit scope_exit(Function function) : function(std::move(function)) {}
    scope_exit(const scope_exit&) = delete;
    scope_exit& operator=(const scope_exit&) = delete;
    ~scope_exit() { if (active) function(); }
    void release() noexcept { active = false; }

private:
    Function function;
    bool active{ true };
};

template<class Function>
scope_exit(Function) -> scope_exit<Function>;

template<class CharT>
using basic_zstring = std::basic_string_view<CharT>;
using zstring = basic_zstring<char>;
using zwstring = basic_zstring<wchar_t>;
template<class T>
using observer = T;

template<class T>
struct ssizeof {
    static constexpr std::ptrdiff_t value = static_cast<std::ptrdiff_t>(sizeof(T));
    constexpr operator std::ptrdiff_t() const noexcept { return value; }
    constexpr std::ptrdiff_t operator()() const noexcept { return value; }
};
template<class T>
inline constexpr std::ptrdiff_t ssizeof_v = ssizeof<T>::value;

template<class To, class From>
[[nodiscard]] auto adjust_pointer(From* pointer, std::ptrdiff_t adjustment) noexcept
{
    const auto address = pointer ? reinterpret_cast<std::uintptr_t>(pointer) + adjustment : 0;
    if constexpr (std::is_const_v<From> && std::is_volatile_v<From>) {
        return reinterpret_cast<std::add_cv_t<To>*>(address);
    } else if constexpr (std::is_const_v<From>) {
        return reinterpret_cast<std::add_const_t<To>*>(address);
    } else if constexpr (std::is_volatile_v<From>) {
        return reinterpret_cast<std::add_volatile_t<To>*>(address);
    } else {
        return reinterpret_cast<To*>(address);
    }
}

/// Atomic reference wrapper accepting the volatile engine fields used upstream.
template<class T>
class atomic_ref {
public:
    static_assert(std::is_integral_v<T>, "engine atomic_ref fields must be integral");

    explicit atomic_ref(volatile T& object) noexcept : object(std::addressof(object)) {}

    [[nodiscard]] T load(std::memory_order order = std::memory_order_seq_cst) const noexcept
    {
        return __atomic_load_n(object, builtin_order(order));
    }

    void store(T desired, std::memory_order order = std::memory_order_seq_cst) noexcept
    {
        __atomic_store_n(object, desired, builtin_order(order));
    }

    T exchange(T desired, std::memory_order order = std::memory_order_seq_cst) noexcept
    {
        return __atomic_exchange_n(object, desired, builtin_order(order));
    }

    bool compare_exchange_weak(T& expected, T desired,
                               std::memory_order success = std::memory_order_seq_cst,
                               std::memory_order failure = std::memory_order_seq_cst) noexcept
    {
        return __atomic_compare_exchange_n(object, &expected, desired, true,
                                           builtin_order(success), builtin_order(failure));
    }

    T operator=(T desired) noexcept
    {
        store(desired);
        return desired;
    }

    T operator++() noexcept { return __atomic_add_fetch(object, T{1}, __ATOMIC_SEQ_CST); }
    T operator++(int) noexcept { return __atomic_fetch_add(object, T{1}, __ATOMIC_SEQ_CST); }
    T operator--() noexcept { return __atomic_sub_fetch(object, T{1}, __ATOMIC_SEQ_CST); }
    T operator--(int) noexcept { return __atomic_fetch_sub(object, T{1}, __ATOMIC_SEQ_CST); }

    operator T() const noexcept { return load(); }

private:
    static constexpr int builtin_order(std::memory_order order) noexcept
    {
        switch (order) {
        case std::memory_order_relaxed: return __ATOMIC_RELAXED;
        case std::memory_order_consume: return __ATOMIC_CONSUME;
        case std::memory_order_acquire: return __ATOMIC_ACQUIRE;
        case std::memory_order_release: return __ATOMIC_RELEASE;
        case std::memory_order_acq_rel: return __ATOMIC_ACQ_REL;
        case std::memory_order_seq_cst: return __ATOMIC_SEQ_CST;
        }
        return __ATOMIC_SEQ_CST;
    }

    volatile T* object;
};

/// Report a fatal engine-allocation failure without depending on Windows logging.
[[noreturn]] inline void report_and_fail(std::string_view message)
{
    std::fprintf(stderr, "CommonLibSSE: %.*s\n", static_cast<int>(message.size()), message.data());
    std::abort();
}

}

namespace WinAPI {

/// Windows x64 critical-section layout used by the preserved engine structures.
struct CRITICAL_SECTION {
    void* debugInfo;
    std::int32_t lockCount;
    std::int32_t recursionCount;
    void* owningThread;
    void* lockSemaphore;
    std::uintptr_t spinCount;
};
static_assert(sizeof(CRITICAL_SECTION) == 0x28);

inline constexpr std::uint32_t MEM_RELEASE = 0x8000;
int VirtualFree(void* address, std::size_t size, std::uint32_t freeType);

}

namespace RE {
namespace stl = ::stl;
namespace WinAPI = ::WinAPI;
using namespace std::literals;
}

namespace REL {
namespace stl = ::stl;
namespace WinAPI = ::WinAPI;
using namespace std::literals;
}

#include "REL/Relocation.h"
#include "RE/B/BSCoreTypes.h"
#include "RE/Offsets.h"
#include "RE/Offsets_NiRTTI.h"
#include "RE/Offsets_RTTI.h"
