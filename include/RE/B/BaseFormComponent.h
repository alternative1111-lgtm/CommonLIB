#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/M/MemoryManager.h"

namespace RE
{
	class BaseFormComponent
	{
	public:
		inline static constexpr auto RTTI = RTTI_BaseFormComponent;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BaseFormComponent();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void InitializeDataComponent() = 0;            // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ClearDataComponent() = 0;                 // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void CopyComponent(BaseFormComponent* a_rhs);  // 03 - { return; }

		TES_HEAP_REDEFINE_NEW();
	};
	static_assert(sizeof(BaseFormComponent) == 0x8);
}
