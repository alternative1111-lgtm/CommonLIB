#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/I/IMemoryStore.h"

namespace RE
{
	enum class MEM_CONTEXT : std::int32_t;

	struct HeapStats
	{
	public:
		// members
		const char*  heapName;              // 00
		std::size_t  memHeapSize;           // 08
		std::size_t  memHeapCommitted;      // 10
		std::size_t  memAllocatedToBlocks;  // 18
		std::int32_t numBlocks;             // 20
		std::int32_t numFreeBlocks;         // 24
		std::size_t  memFreeInBlocks;       // 28
		std::size_t  memUsedInBlocks;       // 30
		std::size_t  smallestFreeBlock;     // 38
		std::size_t  largestFreeBlock;      // 40
		std::size_t  heapOverhead;          // 48
		std::size_t  freeListOverhead;      // 50
		std::size_t  blockOverhead;         // 58
		std::size_t  totalFree;             // 60
	};
	static_assert(sizeof(HeapStats) == 0x68);

	class IMemoryHeap : public IMemoryStore
	{
	public:
		inline static constexpr auto RTTI = RTTI_IMemoryHeap;

		~IMemoryHeap() override = default;  // 00

		// override (IMemoryStore)
		bool  ContainsBlockImpl(const void* a_block) const override { return PointerInHeap(a_block); }                             // 03
		void* AllocateAlignImpl(std::size_t a_size, std::uint32_t a_alignment) override { return Allocate(a_size, a_alignment); }  // 04
		void  DeallocateAlignImpl(void*& a_block) override { Deallocate(a_block, 0); }                                             // 05

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual const char*   GetName() const = 0;                                                      // 07
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void*                       Allocate(std::size_t a_size, std::uint32_t a_alignment) = 0;              // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Deallocate(void* a_mem, std::uint32_t) = 0;                               // 09
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        PointerInHeap(const void* a_pointer) const = 0;                           // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::size_t                 TotalSize(const void* a_pointer) const = 0;                               // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        GetHeapStats(HeapStats* a_stats, bool a_fullBlockInfo) = 0;               // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        ShouldTrySmallBlockPools(std::size_t a_size, MEM_CONTEXT a_context) = 0;  // 0D
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t GetPageSize() const = 0;                                                  // 0E
	};
	static_assert(sizeof(IMemoryHeap) == 0x8);
}
