#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	class BSAnimationGraphManager;
	class BShkbAnimationGraph;
	class NiAVObject;

	class IAnimationGraphManagerHolder
	{
	public:
		inline static constexpr auto RTTI = RTTI_IAnimationGraphManagerHolder;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~IAnimationGraphManagerHolder();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        NotifyAnimationGraph(const BSFixedString& a_eventName);                                                                              // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_out) const = 0;                                             // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        SetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_in) = 0;                                                    // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>& a_nodes);                                                                      // 04 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_out) = 0;                                                            // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_06(void);                                                                                                                        // 06 - { return 1; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_07(void);                                                                                                                        // 07 - { return 1; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_animGraph);                                                        // 08 - { return true; } - sinks the holder to the the source passed in
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_09(void);                                                                                                                        // 09 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_0A(void);                                                                                                                        // 0A - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr);                                           // 0B - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_0C(void);                                                                                                                        // 0C - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        PostChangeAnimationManager(const BSTSmartPointer<BShkbAnimationGraph>& a_arg1, const BSTSmartPointer<BShkbAnimationGraph>& a_arg2);  // 0D - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_0E(void);                                                                                                                        // 0E - { return 1; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t GetGraphVariableCacheSize() const;                                                                                                   // 0F - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        GetGraphVariableImpl1(const BSFixedString& a_variableName, float& a_out) const;                                                      // 10
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        GetGraphVariableImpl2(const BSFixedString& a_variableName, std::int32_t& a_out) const;                                               // 11
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        GetGraphVariableImpl3(const BSFixedString& a_variableName, bool& a_out) const;                                                       // 12

		bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_out) const;
		bool GetGraphVariableFloat(const BSFixedString& a_variableName, float& a_out) const;
		bool GetGraphVariableInt(const BSFixedString& a_variableName, std::int32_t& a_out) const;
		bool GetGraphVariableBool(const BSFixedString& a_variableName, bool& a_out) const;
		bool SetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_in);
	};
	static_assert(sizeof(IAnimationGraphManagerHolder) == 0x8);
}
