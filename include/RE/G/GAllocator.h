#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/G/GAllocatorBaseGH.h"
#include "RE/G/GConstructorMov.h"
#include "RE/G/GStats.h"

namespace RE
{
	template <class T, std::uint32_t SID = GStatGroup::kGStat_Default_Mem>
	struct GAllocatorGH : GAllocatorBaseGH<SID>, GConstructorMov<T>
	{};
}
