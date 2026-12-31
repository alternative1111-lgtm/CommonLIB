#include "PCH.h"

#include "RE/A/Actor.h"
#include "RE/B/BSFixedString.h"
#include "RE/P/PlayerCharacter.h"
#include "RE/T/TESForm.h"
#include "RE/T/TESDataHandler.h"
#include "REL/Relocation.h"
#include "SKSE/PluginLoader.h"
#include "SKSE/Trampoline.h"

#include <type_traits>

static_assert(sizeof(RE::TESForm) == 0x20);
static_assert(sizeof(RE::PlayerCharacter) == 0xBE8);
static_assert(sizeof(RE::BSFixedString) == 0x8);
static_assert(offsetof(RE::TESFileContainer, array) == 0x0);
static_assert(std::is_same_v<decltype(std::declval<REL::Relocation<RE::TESForm>>().get()),
                             RE::TESForm*>);

namespace {

std::atomic<std::uint32_t> g_eventsSeen{ 0 };
std::atomic<std::uint32_t> g_coreSliceState{ 0 };

void OnCommonLibMessage(SKSE::Message*)
{
    g_eventsSeen.fetch_add(1, std::memory_order_relaxed);
}

[[gnu::used]] void InstantiateFixedStringForLinkTest()
{
    RE::BSFixedString emptyString{};
    RE::BSFixedString copiedString(emptyString);
    (void)copiedString;
}

void ExerciseCoreSlice()
{
    std::uint32_t state = 0;
    if (RE::TESDataHandler::GetSingleton()) {
        state |= 1u << 0;
    }
    if (auto* player = RE::PlayerCharacter::GetSingleton()) {
        state |= 1u << 1;
        const RE::TESForm* form = player;
        const RE::TESObjectREFR* reference = player;
        const RE::Actor* actor = player;
        (void)form->GetFormID();
        (void)form->GetFormType();
        (void)reference->GetPosition();
        (void)actor->GetPosition();
        if (form->IsPlayer()) {
            state |= 1u << 2;
        }
    }
    g_coreSliceState.store(state, std::memory_order_relaxed);
}

}

extern "C" __attribute__((visibility("default"))) constinit const SKSE::PluginVersionData
    SKSEPlugin_Version{
        .dataVersion = 1,
        .pluginVersion = 1,
        .pluginName = "CommonLib Test Plugin",
        .compatibleVersions = { 0x01000640u }
    };

extern "C" __attribute__((visibility("default"))) bool
SKSEPlugin_Load(const SKSE::LoadInterface* loadInterface)
{
    if (!loadInterface || !loadInterface->messaging) {
        return false;
    }

    InstantiateFixedStringForLinkTest();
    ExerciseCoreSlice();

    REL::Relocation<RE::TESForm> unresolvedForm{ REL::ID{ 1 } };
    alignas(16) std::array<std::byte, 64> trampolineBuffer{};
    SKSE::Trampoline trampoline(trampolineBuffer);
    const auto trampolineMemory = trampoline.Allocate(16);

    (void)unresolvedForm.get();
    if (!trampolineMemory) {
        return false;
    }

    return loadInterface->messaging->RegisterListener(
        loadInterface->GetPluginHandle(), "CommonLibSSE", OnCommonLibMessage);
}

extern "C" __attribute__((visibility("default"))) std::uint32_t
CommonLibTestPlugin_GetEventCount()
{
    return g_eventsSeen.load(std::memory_order_relaxed);
}

extern "C" __attribute__((visibility("default"))) std::uint32_t
CommonLibTestPlugin_GetCoreSliceState()
{
    return g_coreSliceState.load(std::memory_order_relaxed);
}
