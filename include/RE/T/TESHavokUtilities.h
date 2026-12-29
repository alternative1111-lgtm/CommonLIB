#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class hkpCollidable;
	class TESObjectREFR;

	namespace TESHavokUtilities
	{
		TESObjectREFR* FindCollidableRef(const hkpCollidable& a_linkedCollidable);
	}
}
