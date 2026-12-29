#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSPointerHandle.h"

namespace RE
{
	struct REF_ACTIVATE_DATA
	{
	public:
		// members
		ObjectRefHandle activateRef;    // 00
		float           activateDelay;  // 04
	};
	static_assert(sizeof(REF_ACTIVATE_DATA) == 0x8);
}
