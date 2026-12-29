#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	template <class T, class Allocator, class SizePolicy>
	struct GArrayDataBase
	{
	public:
		// members
		T*         data;    // 00
		UPInt      size;    // 08
		SizePolicy policy;  // 10
	};
}
