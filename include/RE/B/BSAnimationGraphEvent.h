#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSFixedString.h"

namespace RE
{
	class TESObjectREFR;

	struct BSAnimationGraphEvent
	{
	public:
		// members
		const BSFixedString  tag;      // 00
		const TESObjectREFR* holder;   // 08
		const BSFixedString  payload;  // 10
	};
	static_assert(sizeof(BSAnimationGraphEvent) == 0x18);
}
