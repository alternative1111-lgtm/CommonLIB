#include "PCH.h"

#include "RE/ABI/StarterSliceIDs.h"
#include "RE/T/TESDataHandler.h"
#include "REL/ID.h"

namespace RE
{
	TESDataHandler* TESDataHandler::GetSingleton()
	{
		const auto address = REL::ID{ ABI::StarterSliceIDs::kTESDataHandlerSingleton }.address();
		if (!address) {
			return nullptr;
		}

		TESDataHandler* singleton = nullptr;
		std::memcpy(&singleton, reinterpret_cast<const void*>(address), sizeof(singleton));
		return singleton;
	}
}
