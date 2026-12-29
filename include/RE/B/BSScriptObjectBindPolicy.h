#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSAtomic.h"
#include "RE/B/BSTHashMap.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class IVirtualMachine;
		class Object;
		struct IVMObjectBindInterface;

		class ObjectBindPolicy
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__ObjectBindPolicy;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~ObjectBindPolicy();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_01(void) = 0;  // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_02(void) = 0;  // 02
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_03(void) = 0;  // 03
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_04(void) = 0;  // 04
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_05(void) = 0;  // 05
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_06(void) = 0;  // 06
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_07(void) = 0;  // 07
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_08(void) = 0;  // 08
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_09(void) = 0;  // 09
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_0A(void) = 0;  // 0A
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_0B(void) = 0;  // 0B
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_0C(void) = 0;  // 0C

			void BindObject(BSTSmartPointer<Object>& a_objectPtr, VMHandle a_handle);

			// members
			IVirtualMachine*               vm;                   // 08
			IVMObjectBindInterface*        bindInterface;        // 10
			mutable BSSpinLock             attachedScriptsLock;  // 18
			BSTHashMap<VMHandle, UnkValue> attachedScripts;      // 20
		};
		static_assert(sizeof(ObjectBindPolicy) == 0x50);
	}
}
