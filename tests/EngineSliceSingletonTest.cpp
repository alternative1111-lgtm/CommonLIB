#include "CommonLibBridge.h"
#include "RE/ABI/StarterSliceIDs.h"
#include "RE/P/PlayerCharacter.h"
#include "RE/T/TESDataHandler.h"

#include <cstddef>
#include <cstdint>
#include <vector>

int main()
{
	constexpr auto tableSize =
		static_cast<std::size_t>(RE::ABI::StarterSliceIDs::kPlayerCharacterSingleton) + 1;
	std::vector<std::uintptr_t> offsets(tableSize);

	alignas(RE::TESDataHandler) std::byte dataHandlerStorage[sizeof(RE::TESDataHandler)]{};
	alignas(RE::PlayerCharacter) std::byte playerStorage[sizeof(RE::PlayerCharacter)]{};
	auto* dataHandler = reinterpret_cast<RE::TESDataHandler*>(dataHandlerStorage);
	auto* player = reinterpret_cast<RE::PlayerCharacter*>(playerStorage);
	RE::TESDataHandler* dataHandlerGlobal = dataHandler;
	RE::PlayerCharacter* playerGlobal = player;

	offsets[RE::ABI::StarterSliceIDs::kTESDataHandlerSingleton] =
		reinterpret_cast<std::uintptr_t>(&dataHandlerGlobal);
	offsets[RE::ABI::StarterSliceIDs::kPlayerCharacterSingleton] =
		reinterpret_cast<std::uintptr_t>(&playerGlobal);

	if (CommonLib_RegisterOffsetTable("", offsets.data(), offsets.size()) != 0 ||
		RE::TESDataHandler::GetSingleton() != dataHandler ||
		RE::PlayerCharacter::GetSingleton() != player) {
		return 1;
	}

	if (CommonLib_RegisterOffsetTable("", nullptr, 0) != 0 ||
		RE::TESDataHandler::GetSingleton() != nullptr ||
		RE::PlayerCharacter::GetSingleton() != nullptr) {
		return 2;
	}

	return 0;
}
