#include "RE/ABI/Win64VTable.h"

#include <cstddef>
#include <cstdint>

namespace {

struct FakeObject {
    void** vtable;
};

struct ThunkState {
    std::uintptr_t expectedTarget;
    RE::ABI::Win64IntegerArguments received{};
    bool called{ false };
    bool accept{ true };
};

bool Dispatch(void* context, std::uintptr_t target,
              const RE::ABI::Win64IntegerArguments* arguments,
              std::uintptr_t* result)
{
    auto* state = static_cast<ThunkState*>(context);
    if (!state || !arguments || !result || target != state->expectedTarget) {
        return false;
    }
    state->received = *arguments;
    state->called = true;
    *result = 0x9876;
    return state->accept;
}

}

int main()
{
    constexpr RE::ABI::AArch64IntegerArguments aarch64{ 1, 2, 3, 4 };
    constexpr auto win64 = RE::ABI::ToWin64Arguments(aarch64);
    static_assert(win64.rcx == 1 && win64.rdx == 2 && win64.r8 == 3 && win64.r9 == 4);
    constexpr auto roundTrip = RE::ABI::ToAArch64Arguments(win64);
    static_assert(roundTrip.x0 == 1 && roundTrip.x1 == 2 &&
                  roundTrip.x2 == 3 && roundTrip.x3 == 4);
    static_assert(RE::ABI::ToAArch64Return(0x55) == 0x55);

    void* slots[] = { reinterpret_cast<void*>(std::uintptr_t{ 0x1234 }) };
    FakeObject object{ slots };
    ThunkState state{ 0x1234 };
    std::uintptr_t result = 0;

    using SlotType = void (*)();
    if (!RE::ABI::CallWin64VTableSlot<SlotType>(
            &object, 0, 1, aarch64, Dispatch, &state, &result)) {
        return 1;
    }
    if (!state.called || state.received.rcx != 1 || state.received.rdx != 2 ||
        state.received.r8 != 3 || state.received.r9 != 4 || result != 0x9876) {
        return 2;
    }

    if (RE::ABI::GetWin64VTableSlot<SlotType>(&object, 1, 1) != nullptr) {
        return 3;
    }
    if (RE::ABI::CallWin64VTableSlot<SlotType>(
            &object, 1, 1, aarch64, Dispatch, &state, &result)) {
        return 4;
    }
    if (RE::ABI::CallWin64VTableSlot<SlotType>(
            &object, 0, 1, aarch64, nullptr, &state, &result)) {
        return 5;
    }

    state.called = false;
    state.accept = false;
    result = 0xfeed;
    if (RE::ABI::CallWin64VTableSlot<SlotType>(
            &object, 0, 1, aarch64, Dispatch, &state, &result)) {
        return 6;
    }
    if (result != 0xfeed) {
        return 7;
    }
    return 0;
}
