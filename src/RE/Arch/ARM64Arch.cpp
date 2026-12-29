#include "PCH.h"
#include "RE/Arch/Arch.h"
#include "RE/Platform/Platform.h"

namespace RE::Arch {
namespace {
struct ModuleSearch {
    const char* name;
    std::uintptr_t address;
};

int FindModule(dl_phdr_info* info, std::size_t, void* data)
{
    auto* search = static_cast<ModuleSearch*>(data);
    if (!search || search->address != 0) {
        return search ? 1 : 0;
    }

    const char* name = info->dlpi_name ? info->dlpi_name : "";
    if (search->name == nullptr || *search->name == '\0' || ::strstr(name, search->name) != nullptr) {
        search->address = info->dlpi_addr;
        return 1;
    }
    return 0;
}

#pragma pack(push, 1)
struct AbsoluteJump {
    std::uint32_t ldrX16;
    std::uint32_t brX16;
    std::uint64_t destination;
};
#pragma pack(pop)
}

std::uintptr_t GetModuleBaseAddress(const char* moduleName)
{
    ModuleSearch search{moduleName, 0};
    ::dl_iterate_phdr(FindModule, &search);
    return search.address;
}

bool WriteAbsoluteJump(std::uintptr_t address, std::uintptr_t destination)
{
    if (address == 0) {
        return false;
    }
    if (!RE::Platform::SetMemoryProtection(address, sizeof(AbsoluteJump),
                                            static_cast<RE::Platform::Protection>(
                                                RE::Platform::Read | RE::Platform::Write | RE::Platform::Execute))) {
        return false;
    }

    AbsoluteJump jump{};
    jump.ldrX16 = 0x58000050;
    jump.brX16 = 0xd61f0200;
    jump.destination = destination;
    ::memcpy(reinterpret_cast<void*>(address), &jump, sizeof(jump));
    FlushInstructionCache(address, sizeof(jump));
    return true;
}

void FlushInstructionCache(std::uintptr_t address, std::size_t size)
{
    auto* start = reinterpret_cast<char*>(address);
    __builtin___clear_cache(start, start + size);
}

}
