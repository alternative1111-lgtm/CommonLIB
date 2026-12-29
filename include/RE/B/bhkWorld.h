#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/bhkSerializable.h"

namespace RE
{
	class bhkWorld : public bhkSerializable
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkWorld;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkWorld;

		~bhkWorld() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_32(void);  // 32
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_33(void);  // 33
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_34(void);  // 34
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_35(void);  // 35
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_36(void);  // 36

		// members
		std::uint8_t unk0020[0xC600 - 0x0020];  // 0020
	};
	static_assert(sizeof(bhkWorld) == 0xC600);
}
