#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/F/FileID.h"

namespace RE
{
	namespace BSResource
	{
		struct ID : public FileID
		{
		public:
			// members
			std::uint32_t dir;  // 0
		};
		static_assert(sizeof(ID) == 0xC);
	}
}
