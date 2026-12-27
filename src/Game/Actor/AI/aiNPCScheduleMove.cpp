#include "Game/Actor/AI/aiNPCScheduleMove.h"

#include "Game/Actor/AI/aiNPCMoveUtils.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

bool NPCScheduleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCScheduleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mDoorSearchDelay.reset(16.0f);
}

void NPCScheduleMove::calc_() {
    if (!(mDoorSearchDelay.value <= sead::Mathf::epsilon()))
        mDoorSearchDelay.update();
}

void NPCScheduleMove::leave_() {
    if (mDoorSearchDelay.value <= sead::Mathf::epsilon())
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsNearDoor, false);
}

void NPCScheduleMove::setScheduleASKeys() {
    if (auto* schedule = mActor->getSchedule()) {
        mActor->getASList()->goLimpFromHeadShotMaybe(55, schedule->mNodeParams.mEmotion, 0);
        mActor->getASList()->goLimpFromHeadShotMaybe(56, schedule->mNodeParams.mEmotion, 0);
    }
}

// NON_MATCHING: The compiler selects the rain reaction field by address instead of branching to a
// separate load. The reaction switch and sensor calls agree.
void NPCScheduleMove::setAwarenessMode(bool moving, bool rain_shelter) {
    act::NPC* npc;
    ksys::act::Schedule* schedule;
    if (!npc_move::getNpcAndSchedule(*this, npc, schedule))
        return;

    setNpcThreatReactionEnabledMaybe(mActor, true);
    npc->mFlags &= ~(1 << 8);
    npc->mScheduleReactionEnabled = true;
    auto* awareness = mActor->getAwareness();
    if (awareness)
        awareness->enableSensor(2);

    const auto& node = schedule->mNodeParams;
    s32 type;
    if (rain_shelter)
        type = node.mWaitRainReactionType;
    else
        type = moving ? node.mMoveReactionType : node.mWaitReactionType;
    switch (type) {
    case 1:
        npc->mScheduleReactionEnabled = false;
        break;
    case 2:
        setNpcThreatReactionEnabledMaybe(mActor, false);
        npc->mScheduleReactionEnabled = false;
        if (awareness)
            awareness->disableSensor(2);
        break;
    case 3:
        npc->mFlags |= 1 << 8;
        break;
    case 5:
        npc->mFlags &= ~(1 << 7);
        if (awareness)
            awareness->disableSensor(2);
        break;
    case 6:
        npc->mScheduleReactionEnabled = false;
        npc->mFlags |= 1 << 8;
        break;
    }
    npc->mScheduleReactionType = type;
}

void NPCScheduleMove::setPostureASKeyString(bool moving, bool rain_shelter) {
    if (auto* schedule = mActor->getSchedule()) {
        const auto& node = schedule->mNodeParams;
        sead::SafeString key;
        if (rain_shelter)
            key = act::getNPCPostureASKeyString(node.mWaitRainPosture);
        else
            key = act::getNPCPostureASKeyString(moving ? node.mMovePosture : node.mWaitPosture);
        mActor->getASList()->goLimpFromHeadShotMaybe(59, key, 0);
    }
}

void NPCScheduleMove::changeStandingOrCrouchingForm(bool crouching) {
    const sead::SafeString form = crouching ? "Crouching" : "Standing";
    auto* controller = mActor->getCharacterController();
    if (!controller || !mActor->getPhysics())
        return;
    const s32 idx = mActor->getPhysics()->findFormIdx(form);
    if (idx >= 0)
        controller->setForm(idx);
}

// NON_MATCHING: The target link address is calculated earlier. The same lock still covers only
// the requester link acquisition, before the send.
bool NPCScheduleMove::sendMessageToDoorWithinOpenDistance() {
    auto* door = findDoorWithinOpenDistance();
    if (!door)
        return false;
    auto& target = door->getTargetLink();
    mOpenDoorSender.setRequester(mActor);
    mOpenDoorSender.sendMessageToProcLink(&target, true);
    return true;
}

void NPCScheduleMove::loadParams_() {}

}  // namespace uking::ai
