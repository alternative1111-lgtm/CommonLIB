#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSISoundDescriptor.h"

namespace RE
{
	class BGSSoundCategory;
	class TESFile;
	class TESForm;

	class BGSSoundDescriptor : public BSISoundDescriptor
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSoundDescriptor;

		~BGSSoundDescriptor() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        InitSound(TESForm* a_src);  // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        LoadSound(TESFile* a_mod);  // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t GetType() const = 0;        // 05 - CRC hash of class name
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_06(void) = 0;           // 06

		// members
		BGSSoundCategory* category;              // 08 - GNAM
		FormID            alternateSoundFormID;  // 10 - SNAM
		std::uint32_t     pad14;                 // 14
	};
	static_assert(sizeof(BGSSoundDescriptor) == 0x18);
}
