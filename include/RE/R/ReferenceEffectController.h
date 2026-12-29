#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BGSArtObject;
	class BGSLoadGameBuffer;
	class BGSSaveGameBuffer;
	class NiAVObject;
	class NiPoint3;
	class ReferenceEffect;
	class TESEffectShader;
	class TESObjectREFR;

	class ReferenceEffectController
	{
	public:
		inline static constexpr auto RTTI = RTTI_ReferenceEffectController;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ReferenceEffectController();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             Unk_01(void);                                   // 01 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             Unk_02(void);                                   // 02 - { return 0.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             Unk_03(void);                                   // 03 - { return 1.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             Unk_04(void);                                   // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual const NiPoint3&  GetSourcePosition();                            // 05 - { return NiPoint3(); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetUseSourcePosition();                         // 06 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetNoInitialFlare();                            // 07 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetEffectPersists();                            // 08 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetGoryVisuals();                               // 09 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             RemoveHitEffect(ReferenceEffect* a_refEffect);  // 0A - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESObjectREFR*   GetTargetReference() = 0;                       // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BGSArtObject*    GetHitEffectArt() = 0;                          // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESEffectShader* GetHitEffectShader() = 0;                       // 0D
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetManagerHandlesSaveLoad() = 0;                // 0E
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiAVObject*      GetAttachRoot();                                // 0F - { auto ref = GetTargetReference(); return ref ? ref->Get3D() : 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float            GetParticleAttachExtent();                      // 10 - { return 0.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetUseParticleAttachExtent();                   // 11 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetDoParticles();                               // 12 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetParticlesUseLocalSpace();                    // 13 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetUseRootWorldRotate();                        // 14 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetIsRootActor();                               // 15 - { auto ref = GetTargetReference(); return ref ? ref->formType = FormType::ActorCharacter : false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetClearWhenCellIsUnloaded();                   // 16 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             EffectShouldFaceTarget();                       // 17 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESObjectREFR*   GetFacingTarget();                              // 18 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetShaderUseParentCell();                       // 19 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             EffectAttachesToCamera();                       // 1A - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             EffectRotatesWithCamera();                      // 1B - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetAllowTargetRoot();                           // 1C - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             IsReadyForAttach();                             // 1D - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             SetWindPoint(const NiPoint3& a_point);          // 1E - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual const NiPoint3&  GetWindPoint();                                 // 1F - { return NiPoint3(); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool             GetAllowNo3D();                                 // 20 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             SaveGame(BGSSaveGameBuffer* a_buf);             // 21 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void             LoadGame(BGSLoadGameBuffer* a_buf);             // 22 - { return; }
	};
	static_assert(sizeof(ReferenceEffectController) == 0x8);
}
