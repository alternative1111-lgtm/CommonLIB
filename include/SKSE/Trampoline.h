#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <span>

namespace SKSE {

/// Bump allocator over a caller-owned code buffer.
///
/// The caller must provide writable memory with the required executable-memory
/// policy. This class does not change page permissions or emit instructions.
class Trampoline {
public:
    explicit Trampoline(std::span<std::byte> codeBuffer) noexcept : bytes(codeBuffer) {}

    /// Reserve an aligned region. Alignment must be a nonzero power of two.
    [[nodiscard]] void* Allocate(std::size_t size, std::size_t alignment = 16) noexcept
    {
        if (bytes.empty() || size == 0 || alignment == 0 ||
            (alignment & (alignment - 1)) != 0 || offset > bytes.size()) {
            return nullptr;
        }

        void* location = bytes.data() + offset;
        std::size_t available = bytes.size() - offset;
        if (!std::align(alignment, size, location, available)) {
            return nullptr;
        }

        auto* allocated = static_cast<std::byte*>(location);
        offset = static_cast<std::size_t>(allocated - bytes.data()) + size;
        return location;
    }

    /// Emit an AArch64 absolute branch island (`ldr x16; br x16; .quad target`).
    ///
    /// The caller must provide writable/executable storage and arrange any
    /// platform-specific permission transitions before invoking generated code.
    /// This does not relocate displaced instructions or patch a function entry.
    [[nodiscard]] void* AllocateAbsoluteJump(std::uintptr_t target) noexcept
    {
        if (target == 0) {
            return nullptr;
        }

        auto* code = static_cast<std::byte*>(Allocate(16, 4));
        if (!code) {
            return nullptr;
        }

        constexpr std::array<std::byte, 8> branch{
            std::byte{ 0x50 }, std::byte{ 0x00 }, std::byte{ 0x00 }, std::byte{ 0x58 },
            std::byte{ 0x00 }, std::byte{ 0x02 }, std::byte{ 0x1F }, std::byte{ 0xD6 }
        };
        std::memcpy(code, branch.data(), branch.size());
        for (std::size_t i = 0; i < sizeof(target); ++i) {
            code[branch.size() + i] = static_cast<std::byte>((target >> (i * 8)) & 0xFF);
        }
        __builtin___clear_cache(reinterpret_cast<char*>(code),
                                reinterpret_cast<char*>(code + 16));
        return code;
    }

    [[nodiscard]] std::size_t Capacity() const noexcept { return bytes.size(); }
    [[nodiscard]] std::size_t Used() const noexcept { return offset; }

    void Reset() noexcept { offset = 0; }

private:
    std::span<std::byte> bytes;
    std::size_t offset{ 0 };
};

}
