#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/G/GFxLogConstants.h"

namespace RE
{
	template <class Derived>
	class GFxLogBase : public GFxLogConstants
	{
	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~GFxLogBase() {}  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool IsVerboseActionErrors() const { return true; }  // 01
	};
	static_assert(sizeof(GFxLogBase<void*>) == 0x8);
}
