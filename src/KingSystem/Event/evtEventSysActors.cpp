#include "KingSystem/Event/evtEventSysActors.h"

#include <nn/os.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/GameConfig.h"

namespace ksys::evt {

EventSysActors::ActorGroupArray::ActorGroupArray() = default;

EventSysActors::EventSysActors() = default;

nn::os::TlsSlot sCoreIndexTlsSlot;

// NON_MATCHING: the compiler keeps the selected index in a register instead of spilling it to the
// stack and reloading it with a sign extension, and orders the out-of-range clamp comparison
// differently; the selected handle and the returned actor are identical.
act::Actor* EventSysActors::getActor() {
    s32 idx;
    const auto tls_value = nn::os::GetTlsValue(sCoreIndexTlsSlot);
    if (tls_value != 0)
        idx = s32(tls_value) - 1;
    else
        idx = s32(nn::os::GetCurrentCoreNumber());

    if (u32(idx) >= 3)
        idx = 0;

    auto* proc = mEventSystemActorHandles[idx].mProcLink.getProc(nullptr, nullptr);
    return sead::DynamicCast<act::Actor>(proc);
}

void EventSysActors::loadEventSystemActors(sead::Heap* heap) {
    // Kept volatile so the value stays on the stack, as in the original.
    auto* config = reinterpret_cast<GameConfigVirtuals*>(GameConfig::getInstance());
    volatile s32 game_mode = config->returnTrue();
    if (game_mode != 1)
        return;

    act::InstParamPack params;
    params->addSystemBits();

    act::ActorCreator::instance()->requestCreateActor(
        "EventSystemActor", heap, &mEventSystemActorHandles[0].mProcHandle, &params, nullptr, 1);
    act::ActorCreator::instance()->requestCreateActor(
        "EventSystemActor", heap, &mEventSystemActorHandles[1].mProcHandle, &params, nullptr, 1);
    act::ActorCreator::instance()->requestCreateActor(
        "EventSystemActor", heap, &mEventSystemActorHandles[2].mProcHandle, &params, nullptr, 1);

    mGroupArray.mGroups[0].mTag = sead::SafeString("EventSystemActor");
    mGroupArray.mGroups[1].mTag = sead::SafeString("SceneSoundCtrlTag");
    mGroupArray.mGroups[2].mTag = sead::SafeString("SoundTriggerTag");

    for (auto& group : mGroupArray.mGroups) {
        for (auto& handle : group.mHandles) {
            act::ActorCreator::instance()->requestCreateActor(
                group.mTag.cstr(), heap, &handle.mProcHandle, &params, nullptr, 1);
        }
    }
}

bool EventSysActors::finishedLoading() {
    // Kept volatile so the value stays on the stack, as in the original.
    auto* config = reinterpret_cast<GameConfigVirtuals*>(GameConfig::getInstance());
    volatile s32 game_mode = config->returnTrue();
    if (game_mode != 1)
        return true;

    bool ready = true;

    for (auto& handle : mEventSystemActorHandles) {
        if (!handle.mProcLink.hasProc()) {
            handle.ready();
            ready = false;
        }
    }

    for (auto& group : mGroupArray.mGroups) {
        for (auto& handle : group.mHandles) {
            if (!handle.mProcLink.hasProc()) {
                handle.ready();
                ready = false;
            }
        }
    }

    return ready;
}

}  // namespace ksys::evt
