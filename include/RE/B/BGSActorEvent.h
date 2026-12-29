#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSPointerHandle.h"

namespace RE
{
	struct BGSActorEvent
	{
	public:
		// members
		ActorHandle actor;  // 0
	};
	static_assert(sizeof(BGSActorEvent) == 0x4);
}
