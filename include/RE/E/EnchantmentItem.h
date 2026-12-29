#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/F/FormTypes.h"
#include "RE/M/MagicItem.h"
#include "RE/M/MagicSystem.h"

namespace RE
{
	class EnchantmentItem : public MagicItem
	{
	public:
		inline static constexpr auto RTTI = RTTI_EnchantmentItem;
		inline static constexpr auto FORMTYPE = FormType::Enchantment;

		enum class EnchantmentFlag
		{
			kNone = 0,
			kCostOverride = 1 << 0,
			kFoodItem = 1 << 1,
			kExtendDuration = 1 << 3
		};

		struct RecordFlags
		{
			enum RecordFlag : std::uint32_t
			{
				kDeleted = 1 << 5,
				kIgnored = 1 << 12
			};
		};

		class Data  // ENIT
		{
		public:
			// members
			std::int32_t                                     costOverride;      // 00
			stl::enumeration<EnchantmentFlag, std::uint32_t> flags;             // 04
			MagicSystem::CastingType                         castingType;       // 08
			std::int32_t                                     chargeOverride;    // 0C
			MagicSystem::Delivery                            delivery;          // 10
			MagicSystem::SpellType                           spellType;         // 14
			float                                            chargeTime;        // 18
			std::uint32_t                                    pad1C;             // 1C
			EnchantmentItem*                                 baseEnchantment;   // 20
			BGSListForm*                                     wornRestrictions;  // 28
		};
		static_assert(sizeof(Data) == 0x30);

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~EnchantmentItem();  // 00

		// override (MagicItem)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     InitializeData() override;                                 // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     ClearData() override;                                      // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     InitItemImpl() override;                                   // 13
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual MagicSystem::SpellType   GetSpellType() const override;                             // 53 - { return data.spellType; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     SetCastingType(MagicSystem::CastingType a_type) override;  // 54 - { data.castingType = a_type; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual MagicSystem::CastingType GetCastingType() const override;                           // 55 - { return data.castingType; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     SetDelivery(MagicSystem::Delivery a_type) override;        // 56 - { if (Unk_58()) { data.delivery = a_type; } }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual MagicSystem::Delivery    GetDelivery() const override;                              // 57 - { return data.delivery; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float                    GetChargeTime() const override;                            // 64
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ActorValue               GetAssociatedSkill() const override;                       // 66 - { return ActorValue::kEnchanting; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t            GetChunkID() override;                                     // 68 - { return 'ENIT'; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     CopyMagicItemData(MagicItem* a_src) override;              // 69
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual const MagicItem::Data*   GetData1() const override;                                 // 6C - { return &data; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual MagicItem::Data*         GetData2() override;                                       // 6D - { return &data; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t            GetDataSize() const override;                              // 6E - { return 0x30; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     InitFromChunk(TESFile* a_mod) override;                    // 6F
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                     InitChunk() override;                                      // 70

		// members
		Data data;  // 90 - ENIT
	};
	static_assert(sizeof(EnchantmentItem) == 0xC0);
}
