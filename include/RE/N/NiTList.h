#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiTDefaultAllocator.h"
#include "RE/N/NiTPointerListBase.h"

namespace RE
{
	template <class T>
	class NiTList : public NiTPointerListBase<NiTDefaultAllocator<T>, T>
	{
	public:
	};
	static_assert(sizeof(NiTList<void*>) == 0x18);
}
