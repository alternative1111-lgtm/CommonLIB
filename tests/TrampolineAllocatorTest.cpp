#include "SKSE/Trampoline.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

int main()
{
    alignas(64) std::array<std::byte, 64> storage{};
    SKSE::Trampoline trampoline(storage);

    if (trampoline.Capacity() != storage.size() || trampoline.Used() != 0) {
        return 1;
    }

    void* first = trampoline.Allocate(8);
    if (first != storage.data() || trampoline.Used() != 8) {
        return 2;
    }

    void* aligned = trampoline.Allocate(16, 16);
    if (!aligned || reinterpret_cast<std::uintptr_t>(aligned) % 16 != 0 ||
        trampoline.Used() != 32) {
        return 3;
    }

    if (trampoline.Allocate(1, 3) || trampoline.Allocate(0) ||
        trampoline.Allocate(storage.size()) || trampoline.Used() != 32) {
        return 4;
    }

    trampoline.Reset();
    if (trampoline.Used() != 0 || trampoline.Allocate(storage.size()) != storage.data() ||
        trampoline.Allocate(1) != nullptr) {
        return 5;
    }

    alignas(16) std::array<std::byte, 32> codeStorage{};
    SKSE::Trampoline codeTrampoline(codeStorage);
    if (codeTrampoline.AllocateAbsoluteJump(0) != nullptr ||
        codeTrampoline.Used() != 0) {
        return 6;
    }
    auto* jump = static_cast<std::byte*>(
        codeTrampoline.AllocateAbsoluteJump(0x123456789ABCDEF0ull));
    constexpr std::array<std::byte, 8> expectedBranch{
        std::byte{ 0x50 }, std::byte{ 0x00 }, std::byte{ 0x00 }, std::byte{ 0x58 },
        std::byte{ 0x00 }, std::byte{ 0x02 }, std::byte{ 0x1F }, std::byte{ 0xD6 }
    };
    if (!jump || !std::equal(expectedBranch.begin(), expectedBranch.end(), jump)) {
        return 7;
    }
    std::uintptr_t emittedTarget = 0;
    for (std::size_t i = 0; i < sizeof(emittedTarget); ++i) {
        emittedTarget |= static_cast<std::uintptr_t>(
            std::to_integer<unsigned char>(jump[8 + i])) << (i * 8);
    }
    if (emittedTarget != 0x123456789ABCDEF0ull || codeTrampoline.Used() != 16) {
        return 8;
    }
    return 0;
}
