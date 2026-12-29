#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkRefPtr.h"
#include "RE/N/NiObject.h"

namespace RE
{
	class hkReferencedObject;

	class bhkRefObject : public NiObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkRefObject;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkRefObject;

		~bhkRefObject() override;  // 00

		// override(NiObject)
		[[nodiscard]] const NiRTTI* GetRTTI() const override;  // 02

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_25(void);  // 25
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_26(void);  // 26

		// members
		hkRefPtr<hkReferencedObject> referencedObject;  // 10
	};
	static_assert(sizeof(bhkRefObject) == 0x18);
}
