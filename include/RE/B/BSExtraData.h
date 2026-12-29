#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/E/ExtraDataTypes.h"
#include "RE/M/MemoryManager.h"

namespace RE
{
	class BSExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSExtraData;
		inline static constexpr auto EXTRADATATYPE = ExtraDataType::kNone;

		BSExtraData();
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSExtraData() = default;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual ExtraDataType GetType() const = 0;                         // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        IsNotEqual(const BSExtraData* a_rhs) const;  // 02 - { return false; }

		static BSExtraData* Create(std::size_t a_size, std::uintptr_t a_vtbl);
		template <class T>
		static T* Create(std::uintptr_t a_vtbl);

		bool operator==(const BSExtraData& a_rhs) const;
		bool operator!=(const BSExtraData& a_rhs) const;

		TES_HEAP_REDEFINE_NEW();

		// members
		BSExtraData* next;  // 08
	};
	static_assert(sizeof(BSExtraData) == 0x10);

	template <class T>
	T* BSExtraData::Create(std::uintptr_t a_vtbl)
	{
		return static_cast<T*>(Create(sizeof(T), a_vtbl));
	}
}
