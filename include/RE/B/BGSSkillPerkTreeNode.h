#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSTArray.h"

namespace RE
{
	class ActorValueInfo;
	class BGSPerk;

	class BGSSkillPerkTreeNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSkillPerkTreeNode;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BGSSkillPerkTreeNode();  // 00

		// members
		std::uint32_t                   index;               // 08 - INAM
		std::uint32_t                   unk0C;               // 0C
		BSTArray<BGSSkillPerkTreeNode*> children;            // 10 - CNAM
		BSTArray<BGSSkillPerkTreeNode*> parents;             // 28
		BGSPerk*                        perk;                // 40 - PNAM
		std::uint32_t                   unk48;               // 48 - FNAM
		std::uint32_t                   perkGridX;           // 4C - XNAM
		std::uint32_t                   perkGridY;           // 50 - YNAM
		std::uint32_t                   unk54;               // 54
		ActorValueInfo*                 associatedSkill;     // 58 - SNAM
		float                           horizontalPosition;  // 60 - HNAM
		float                           verticalPosition;    // 64 - VNAM
	};
	static_assert(sizeof(BGSSkillPerkTreeNode) == 0x68);
}
