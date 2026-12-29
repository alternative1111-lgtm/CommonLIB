#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/G/GArrayDataBase.h"

namespace RE
{
	template <class T, class Allocator, class SizePolicy>
	struct GArrayData : GArrayDataBase<T, Allocator, SizePolicy>
	{
	public:
	};
}
