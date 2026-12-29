#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiTCollection.h"

#define NiTDefaultAllocator DFALL

namespace RE
{
	template <class T>
	class NiTDefaultAllocator
	{
	public:
		void* Allocate()
		{
			return NiMalloc(sizeof(T));
		}

		void Deallocate(void* a_ptr)
		{
			return NiFree(a_ptr);
		}
	};
}
