#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	struct AITimeStamp
	{
	public:
		// members
		float timeStamp;  // 0
	};
	static_assert(sizeof(AITimeStamp) == 0x4);
}
