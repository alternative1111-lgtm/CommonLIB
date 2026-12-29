#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSExtraData.h"
#include "RE/E/ExtraDataTypes.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class BSLines;
	class NiAVObject;

	class ExtraEditorRef3DData : public BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_ExtraEditorRef3DData;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kEditorRef3DData;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ExtraEditorRef3DData();  // 00

		// override (BSExtraData)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ExtraDataType GetType() const override;  // 01 - { return kEditorRef3DData; }

		// members
		NiPointer<NiAVObject> data3D;     // 10
		NiPointer<BSLines>    dataBound;  // 18
	};
	static_assert(sizeof(ExtraEditorRef3DData) == 0x20);
}
