#include "KingSystem/Event/evtEventSysActors.h"

#include <mc/seadCoreInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/GameConfig.h"

namespace ksys::evt {

EventSysActors::ActorGroupArray::ActorGroupArray() = default;

EventSysActors::EventSysActors() = default;

act::Actor* EventSysActors::getActor() {
    const s32 idx = sead::CoreInfo::getCurrentCoreId();
    const s32 core = u32(idx) < 3 ? idx : 0;

    auto* proc = mEventSystemActorHandles[core].mProcLink.getProc(nullptr, nullptr);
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
