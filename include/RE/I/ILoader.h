#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		namespace UnlinkedTypes
		{
			class Object;
		}

		class IStore;

		struct ILoader
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__ILoader;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~ILoader();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ILoader* Clone() = 0;                                                        // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void     SetScriptStore(const BSTSmartPointer<IStore>& a_store) = 0;         // 02
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool     GetClass(const char* a_name, UnlinkedTypes::Object& a_object) = 0;  // 03
		};
		static_assert(sizeof(ILoader) == 0x8);
	}
}
