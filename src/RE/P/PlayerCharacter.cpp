#include "PCH.h"

#include "RE/ABI/StarterSliceIDs.h"
#include "RE/P/PlayerCharacter.h"
#include "REL/ID.h"

namespace RE
{
	static_assert(sizeof(NiPointer<PlayerCharacter>) == sizeof(PlayerCharacter*));

	PlayerCharacter* PlayerCharacter::GetSingleton()
	{
		const auto address = REL::ID{ ABI::StarterSliceIDs::kPlayerCharacterSingleton }.address();
		if (!address) {
			return nullptr;
		}

		PlayerCharacter* singleton = nullptr;
		std::memcpy(&singleton, reinterpret_cast<const void*>(address), sizeof(singleton));
		return singleton;
	}
}
