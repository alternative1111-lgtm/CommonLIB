#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/G/GFxMovie.h"
#include "RE/G/GFxMovieDef.h"
#include "RE/G/GFxStateBag.h"
#include "RE/G/GPoint.h"
#include "RE/G/GRect.h"
#include "RE/G/GViewport.h"

namespace RE
{
	class GColor;
	class GFxEvent;
	class GFxValue;
	class GMatrix3D;
	class GMemoryHeap;
	class GPoint3F;
	class GViewport;
	struct GStatBag;

	class GFxMovieView :
		public GFxMovie,    // 00
		public GFxStateBag  // 10
	{
		friend class GFxCharacter;

	public:
		// ScaleModeType represents the scaling type used for the SWF file stage, corresponds to Stage.scaleMode property in ActionScript.
		enum class ScaleModeType
		{
			kNoScale,   // The size of SWF content is fixed
			kShowAll,   // Makes the entire SWF content visible in the viewport without distortion while maintaining the original aspect ratio
			kExactFit,  // Makes the entire SWF content visible in the viewport without trying to preserve the original aspect ratio
			kNoBorder   // Scales the SWF content to fill whole viewport area, without distortion but possibly with some cropping while maintaining original aspect ratio
		};

		// Alignment type used for the SWF file stage, corresponds to Stage.align property in ActionScript.
		enum class AlignType
		{
			kCenter,
			kTopCenter,
			kBottomCenter,
			kCenterLeft,
			kCenterRight,
			kTopLeft,
			kTopRight,
			kBottomLeft,
			kBottomRight
		};

		enum class HEResult
		{
			kNotHandled = 0,
			kHandled = 1,
			kNoDefaultAction = 2,
			kCompleted = (kHandled | kNoDefaultAction)
		};

		enum class HitTestType
		{
			kBounds = 0,
			kShapes = 1,
			kButtonEvents = 2,
			kShapesNoInvisible = 3
		};

		~GFxMovieView() override;

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetViewport(const GViewport& a_viewDesc);                                                                           // 19 - pure - Sets the render-target surface viewport to which the movie is scaled.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      GetViewport(GViewport* a_viewDesc) const;                                                                           // 1A - pure - Obtains the render-target surface viewport to which the movie is scaled.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetViewScaleMode(ScaleModeType a_type);                                                                             // 1B - pure - Sets the current scale mode for the movie.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual ScaleModeType               GetViewScaleMode() const;                                                                                           // 1C - pure - Obtains the current scale mode for the movie.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetViewAlignment(AlignType a_type);                                                                                 // 1D - pure - Sets the current alignment mode for the movie.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual AlignType                   GetViewAlignment() const;                                                                                           // 1E - pure - Gets the current alignment mode for the movie.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual GRectF                      GetVisibleFrameRect() const;                                                                                        // 1F - pure - Obtains the currently visible rectangle.
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetPerspective3D(const GMatrix3D& a_projMatIn);                                                                     // 20 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetView3D(const GMatrix3D& a_viewMatIn);                                                                            // 21 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual GRectF                      GetSafeRect() const;                                                                                                // 22 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetSafeRect(const GRectF& a_rect);                                                                                  // 23 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      Restart();                                                                                                          // 24 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float                                     Advance(float a_deltaT, std::uint32_t a_frameCatchUpCount = 2);                                                     // 25 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      Display();                                                                                                          // 26 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      DisplayPrePass();                                                                                                   // 27 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetPause(bool a_pause);                                                                                             // 28 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool                        IsPaused() const;                                                                                                   // 29 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetBackgroundColor(const GColor a_bgColor);                                                                         // 2A - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetBackgroundAlpha(float a_alpha);                                                                                  // 2B - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual float                       GetBackgroundAlpha() const;                                                                                         // 2C - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual HEResult                                  HandleEvent(const GFxEvent& a_event);                                                                               // 2D - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      GetMouseState(std::uint32_t a_mouseIndex, float* a_x, float* a_y, std::uint32_t* a_buttons);                        // 2E - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      NotifyMouseState(float a_x, float a_y, std::uint32_t a_buttons, std::uint32_t a_mouseIndex = 0);                    // 2F - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      HitTest(float a_x, float a_y, HitTestType a_testCond = HitTestType::kShapes, std::uint32_t a_controllerIdx = 0);    // 30 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      HitTest3D(GPoint3F* a_ptOut, float a_x, float a_y, std::uint32_t a_controllerIdx = 0);                              // 31 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetExternalInterfaceRetVal(const GFxValue& a_val);                                                                  // 32 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual void*                       GetUserData() const;                                                                                                // 33 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetUserData(void* a_data);                                                                                          // 34 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      AttachDisplayCallback(const char* a_pathToObject, void (*a_callback)(void* a_user), void* a_user);                  // 35 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool                        IsMovieFocused() const;                                                                                             // 36 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      GetDirtyFlag(bool a_doReset = true);                                                                                // 37 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetMouseCursorCount(std::uint32_t a_count);                                                                         // 38 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t               GetMouseCursorCount() const;                                                                                        // 39 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      SetControllerCount(std::uint32_t a_count);                                                                          // 3A - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t               GetControllerCount() const;                                                                                         // 3B - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      GetStats(GStatBag* a_bag, bool a_reset = true);                                                                     // 3C - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual GMemoryHeap*                GetHeap() const;                                                                                                    // 3D - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      ForceCollectGarbage();                                                                                              // 3E - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual GPointF                                   TranslateToScreen(const GPointF& a_p, void* a_userMatrix);                                                          // 3F - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual GRectF                                    TranslateToScreen(const GRectF& a_p, void* a_userMatrix);                                                           // 40 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      TranslateLocalToScreen(const char* a_pathToCharacter, const GPointF& a_pt, GPointF* a_presPt, void* a_userMatrix);  // 41 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                                      SetControllerFocusGroup(std::uint32_t a_controllerIdx, std::uint32_t a_focusGroupIndex);                            // 42 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t               GetControllerFocusGroup(std::uint32_t a_controllerIdx) const;                                                       // 43 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual GFxMovieDef::MemoryContext* GetMemoryContext() const;                                                                                           // 44 - pure
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                                      Release();                                                                                                          // 45 - pure

		void SetViewport(std::int32_t a_bufW, std::int32_t a_bufH, std::int32_t a_left, std::int32_t a_top, std::int32_t a_width, std::int32_t a_height, GViewport::Flag a_flags = GViewport::Flag::kNone);
		void InvokeNoReturn(const char* a_methodName, const GFxValue* a_args, std::uint32_t a_numArgs);
	};
	static_assert(sizeof(GFxMovieView) == 0x18);
}
