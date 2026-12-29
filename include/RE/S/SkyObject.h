#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class NiNode;
	class Sky;

	class SkyObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_SkyObject;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~SkyObject();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiNode* GetRoot();                         // 01 - { return root.get(); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void    Unk_02(void);                      // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void    Update(Sky* a_sky, float a_arg2);  // 03 - { return; }

		// members
		NiPointer<NiNode> root;  // 10
	};
	static_assert(sizeof(SkyObject) == 0x10);
}
