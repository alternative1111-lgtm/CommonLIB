#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/A/AutoRegisterFactory.h"
#include "RE/B/BSTDerivedCreator.h"

namespace RE
{
	// 08
	template <class Derived, class Manager>
	struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Derived, typename Manager::mapped_type>, Manager>
	{
	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~AutoRegisterCreator();  // 00
	};
}
