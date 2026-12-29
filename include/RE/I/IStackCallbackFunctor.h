#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSIntrusiveRefCounted.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class Object;
		class Variable;

		class IStackCallbackFunctor : public BSIntrusiveRefCounted
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__IStackCallbackFunctor;

			IStackCallbackFunctor();
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~IStackCallbackFunctor() = default;  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void operator()(Variable a_result) = 0;                       // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool CanSave() const;                                         // 02 - { return false; }
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void SetObject(const BSTSmartPointer<Object>& a_object) = 0;  // 03

			// members
			std::uint32_t pad0C;  // 0C
		};
		static_assert(sizeof(IStackCallbackFunctor) == 0x10);
	}
}
