#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	namespace BSScript
	{
		class IVMDebugInterface
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__IVMDebugInterface;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~IVMDebugInterface();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_01(void) = 0;  // 01
		};
		static_assert(sizeof(IVMDebugInterface) == 0x8);
	}
}
