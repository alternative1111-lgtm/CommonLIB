#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class bhkWorld;

	class BSIRagdollDriver
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSIRagdollDriver;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSIRagdollDriver();  // 00

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_01(void) = 0;                 // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_02(void) = 0;                 // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_03(void) = 0;                 // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void SetWorld(bhkWorld* a_world) = 0;  // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_05(void) = 0;                 // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_06(void) = 0;                 // 06
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_07(void) = 0;                 // 07
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_08(void) = 0;                 // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_09(void) = 0;                 // 09
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0A(void) = 0;                 // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0B(void) = 0;                 // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0C(void) = 0;                 // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0D(void) = 0;                 // 0D
	};
	static_assert(sizeof(BSIRagdollDriver) == 0x8);
}
