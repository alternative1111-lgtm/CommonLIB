#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/I/IBSTCreator.h"

namespace RE
{
	// 08
	template <class Derived, class Parent>
	struct BSTDerivedCreator : public IBSTCreator<Parent>
	{
	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSTDerivedCreator();  // 00

	protected:
		// override (IBSTCreator<Parent>)
		Parent* CreateImpl() const override;  // 01

	public:
		void Destroy(const Parent* a_val) const override;  // 02

		Derived* Create() const
		{
			return static_cast<Derived*>(CreateImpl());
		}
	};
}
