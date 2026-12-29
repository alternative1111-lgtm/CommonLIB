#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	struct PoisonedWeapon
	{
	public:
		struct Event
		{
		public:
		};
		static_assert(sizeof(Event) == 0x1);
	};
}
