#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSFixedString.h"
#include "RE/B/BSIntrusiveRefCounted.h"
#include "RE/B/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		namespace Internal
		{
			class VirtualMachine;
		}

		class ErrorLogger;
		class Stack;
		class StackFrame;
		class TypeInfo;
		class VMState;

		class IFunction : public BSIntrusiveRefCounted
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__IFunction;

			enum class FunctionType
			{
				kNormal = 0,
				kGetter = 1,
				kSetter = 2
			};

			enum class CallResult
			{
				kCompleted = 0,
				kSetupForVM = 1,
				kInProgress = 2,
				kFailedRetry = 3,
				kFailedAbort = 4
			};

			IFunction();
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~IFunction() = default;  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual const BSFixedString& GetName() const = 0;                                                                                                  // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual const BSFixedString& GetObjectTypeName() const = 0;                                                                                        // 02
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual const BSFixedString& GetStateName() const = 0;                                                                                             // 03
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual TypeInfo             GetReturnType() const = 0;                                                                                            // 04
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint32_t        GetParamCount() const = 0;                                                                                            // 05
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void                 GetParam(std::uint32_t a_idx, BSFixedString& a_nameOut, TypeInfo& a_typeOut) const = 0;                               // 06
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint32_t        GetStackFrameSize() const = 0;                                                                                        // 07
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 GetIsNative() const = 0;                                                                                              // 08
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 GetIsStatic() const = 0;                                                                                              // 09
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 GetIsEmpty() const = 0;                                                                                               // 0A
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual FunctionType         GetFunctionType() const = 0;                                                                                          // 0B
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint32_t        GetUserFlags() const = 0;                                                                                             // 0C
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual const BSFixedString& GetDocString() const = 0;                                                                                             // 0D
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void                 InsertLocals(StackFrame* a_frame) = 0;                                                                                // 0E
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual CallResult           Call(const BSTSmartPointer<Stack>& a_stack, ErrorLogger* a_logger, Internal::VirtualMachine* a_vm, bool a_arg4) = 0;  // 0F
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual const BSFixedString& GetSourceFilename() const = 0;                                                                                        // 10
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 TranslateIPToLineNumber(std::uint32_t a_indexPtr, std::uint32_t& a_lineNumberOut) const = 0;                          // 11
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 GetVarNameForStackIndex(std::uint32_t a_idx, BSFixedString& a_nameOut) const = 0;                                     // 12
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                 CanBeCalledFromTasklets() const = 0;                                                                                  // 13
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void                 SetCallableFromTasklets(bool a_callable) = 0;                                                                         // 14

			// members
			std::uint32_t pad0C;  // 0C
		};
		static_assert(sizeof(IFunction) == 0x10);
	}
}
