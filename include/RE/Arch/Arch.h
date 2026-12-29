#pragma once

#include <cstddef>
#include <cstdint>

namespace RE::Arch {

/// Find the load base of the current process or a named ELF module.
std::uintptr_t GetModuleBaseAddress(const char* moduleName = nullptr);

/// Install an ARM64 absolute branch and flush the affected instruction cache.
bool WriteAbsoluteJump(std::uintptr_t address, std::uintptr_t destination);

/// Flush a range through the compiler's instruction-cache builtin.
void FlushInstructionCache(std::uintptr_t address, std::size_t size);

}
