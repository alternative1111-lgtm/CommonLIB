#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	namespace BSScript
	{
		class IVirtualMachine;
		class StackFrame;

		class ISavePatcherInterface
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__ISavePatcherInterface;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~ISavePatcherInterface();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void PatchStackFrame(StackFrame* a_stackFrame, IVirtualMachine* a_vm) = 0;  // 01
		};
		static_assert(sizeof(ISavePatcherInterface) == 0x8);
	}
}
