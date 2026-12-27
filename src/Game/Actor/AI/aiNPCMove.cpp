#include "Game/Actor/AI/aiNPCMove.h"

#include "Game/Actor/AI/aiIsDoorSearchTargetFilter.h"
#include "Game/Actor/AI/aiNPCMoveUtils.h"
#include "Game/Actor/AI/aiNPCScheduleMove.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpc.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::ai {

using npc_move::addASParameter;

// Both movement AIs own an open-door sender. Keep their lifecycles together so both destructors
// can inline the requester link cleanup while the sender retains its out-of-line destructor.
MessageSenderOpenDoor::~MessageSenderOpenDoor() = default;

NPCScheduleMove::NPCScheduleMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mOpenDoorSender(*mActor) {}

NPCScheduleMove::~NPCScheduleMove() = default;

NPCMove::NPCMove(const InitArg& arg) : ksys::act::ai::Ai(arg), mOpenDoorSender(*mActor) {}

NPCMove::~NPCMove() = default;

bool NPCMove::init_(sead::Heap* heap) {
    mNPC = sead::DynamicCast<act::NPC>(mActor);
    if (mActor->getName() == "Npc_Strange_Beacon")
        mIsStrangeBeacon = true;
    return true;
}

inline void NPCMove::resetMoveASNames() {
    const auto& node = mNodeParams;
    mMoveASName = node.mMoveToAnchorASName.isEmpty() ? "Walk" : node.mMoveToAnchorASName;
    mMoveRainASName =
        node.mMoveToAnchorRainASName.isEmpty() ? "Walk" : node.mMoveToAnchorRainASName;
}

inline void NPCMove::changeForm(const sead::SafeString& form) {
    auto* controller = mActor->getCharacterController();
    if (!controller || !mActor->getPhysics())
        return;
    const s32 idx = mActor->getPhysics()->findFormIdx(form);
    if (idx >= 0)
        controller->setForm(idx);
}

inline void NPCMove::updateBedFlag() {
    auto* npc = mNPC;
    if (mNodeParams.mSleepOnBed == "True")
        npc->mFlags |= act::NPC::cFlagSleepingOnBed;
    else
        npc->mFlags &= ~act::NPC::cFlagSleepingOnBed;
}

inline void NPCMove::applySleepForm() {
    if (mNodeParams.mWaitAnchorASName == "Sleep") {
        if (!act::isZoraNPC(mActor))
            changeForm("Crouching");
    } else {
        mNPC->mFlags &= ~act::NPC::cFlagSleepingOnBed;
    }
}

inline void NPCMove::changeToStandbyOrNearbyMove() {
    if ((mActor->getMtx().getTranslation() - mDestinationPos).length() > 1.5f)
        changeToNearbyMove();
    else
        changeToTransitionStandby(mTransitionStandbyASName, false);
}

// NON_MATCHING: The timer resets are grouped differently, and the two standby paths have separate
// call sites instead of sharing one. The same form changes and sleep checks precede arrival.
void NPCMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* schedule = mNPC ? mActor->getSchedule() : nullptr;
    if (!schedule || !mActor->getCharacterController() || !mActor->getNavMeshCharacter()) {
        setFailed();
        return;
    }
    mNodeParams = schedule->mNodeParams;
    const auto& node = mNodeParams;
    if (mNPC->mArrivedScheduleName != schedule->mTimelineName &&
        mNPC->mArrivedScheduleName != schedule->mPreMeetingTimelineName) {
        mNPC->mArrivedScheduleName = "";
        schedule->mCurrentNodeName = "";
    }
    mReturnAfterTalkTimer.reset(-1.0f, 0.0f);
    mDoorSearchDelay.reset(16.0f);
    mOpenDoorAcknowledged = false;
    if (isSleepSchedule())
        mActor->getASList()->setObjectStateFlag(66, 31, node.mSleepOnBed == "True", 1);
    auto& mover = mNPC->mRailMover;
    mover.reset();

    resetMoveASNames();
    if (!schedule->mCurrentNodeName.isEmpty()) {
        mMoveASName = "Walk";
        mMoveRainASName = "Walk";
    }
    if (sead::SafeString(getName()) == "Meeting") {
        mWaitASName = node.mMeetingASName.isEmpty() ? "Wait" : node.mMeetingASName;
        // A rainy meeting still plays MeetingASName, gated by the rain wait key.
        mWaitRainASName = node.mWaitAnchorRainASName.isEmpty() ? "Wait" : node.mMeetingASName;
    } else {
        mWaitASName = node.mWaitAnchorASName.isEmpty() ? "Wait" : node.mWaitAnchorASName;
        mWaitRainASName =
            node.mWaitAnchorRainASName.isEmpty() ? "Wait" : node.mWaitAnchorRainASName;
    }
    mTransitionStandbyASName =
        node.mWaitForScheduleMoveASName.isEmpty() ? "Wait" : node.mWaitForScheduleMoveASName;

    mHasRainDestination = false;
    sead::FixedSafeString<32> rain_link("Anchor");
    if (schedule->mTimelineName == "Meeting")
        rain_link.append(schedule->mPreMeetingTimelineName);
    else
        rain_link.copy(mDestination_s);
    rain_link.append("_Rain");
    if (ksys::act::findLinkReferenceObj(mActor, rain_link, "", nullptr))
        mHasRainDestination = true;
    const bool rain = act::callIsRainingOrSnowingOrThunderStorm(true) && mHasRainDestination;
    if (!findAnchorTransform(&mDestinationPos, &mDestinationRot, rain)) {
        changeChild("何もしない", nullptr);
        return;
    }

    bool near_anchor = false;
    if (!mActor->isCalc() && mActor->isRegisteredVillager()) {
        near_anchor = (mActor->getMtx().getTranslation() - mDestinationPos).length() < 2.0f;
        changeForm("Standing");
        mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        mNPC->mFlags &= ~act::NPC::cFlagAsleep;
        if (act::isActorInFreeMovingState(mActor))
            act::ensureActorInAirState(mActor);
    }
    if ((!mActor->isCalc() && !mActor->isRegisteredVillager()) || near_anchor) {
        if (isSleepSchedule()) {
            setWakeUpAttention(node.mCanBeAwaken == "True");
            updateBedFlag();
            mNPC->mFlags |= act::NPC::cFlagAsleep;
            applySleepForm();
            mActor->getASList()->setObjectStateFlag(66, 32, true, 1);
        }
        applyWeatherASKeyString();
        setTransformSnappedToGround();
        changeToArrived(false, false);
        return;
    }

    if ((mNPC->mFlags & act::NPC::cFlagAwakened) && schedule->mDisableMoveNext) {
        setNpcThreatReactionEnabledMaybe(mActor, false);
        mActor->getASList()->goLimpFromHeadShotMaybe(59, "Sit", 1);
        if (auto* awareness = mActor->getAwareness())
            awareness->disableSensor(2);
        changeToTransitionStandby("Rest", true);
        return;
    }
    if (!schedule->mCurrentNodeName.isEmpty() && isSleepSchedule()) {
        mActor->getASList()->setObjectStateFlag(66, 32, true, 1);
    } else if (mNPC->mFlags & act::NPC::cFlagAwakened) {
        if (!isAtDestinationPoseWithPosture()) {
            act::setTalkAndLockOnEnabled(mActor, false);
            mNPC->mFlags &= ~act::NPC::cFlagAwakened;
            changeToWakeUp();
            return;
        }
        act::setTalkAndLockOnEnabled(mActor, true);
        mNPC->mFlags &= ~act::NPC::cFlagAsleep;
        setNpcThreatReactionEnabledMaybe(mActor, true);
        mActor->getASList()->setObjectStateFlag(66, 32, false, 1);
    } else if (mNPC->mFlags & act::NPC::cFlagAsleep) {
        mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        act::setTalkAndLockOnEnabled(mActor, false);
        setNpcThreatReactionEnabledMaybe(mActor, false);
        mActor->getASList()->setObjectValue(9, 0, getAnchorSleepGetUpDirectionAngle());
        changeChild("身体を起こす", nullptr);
        return;
    } else {
        act::setTalkAndLockOnEnabled(mActor, true);
        if (schedule->mDisableMoveNext) {
            changeToStandbyOrNearbyMove();
            return;
        }
    }
    changeToNextStateForDestination();
}

inline bool NPCMove::isSleepSchedule() const {
    return sead::SafeString(getName()) == "Sleep" || sead::SafeString(getName()) == "Sleep2";
}

inline bool NPCMove::shouldRunToSleepInRain() const {
    return !act::isZoraNPC(mActor) && isSleepSchedule() &&
           mActor->getParam()->getRes().mGParamList->getNpc()->mIsRunRainWhenGoToSleep.ref();
}

// NON_MATCHING: The first two components of the map anchor rotation are stored separately rather
// than together.
bool NPCMove::findAnchorTransform(sead::Vector3f* pos, sead::Vector3f* rot, bool rain) const {
    if (const auto* target = mNPC->getRideTarget()) {
        *pos = target->mPos;
        *rot = target->mRot;
        return true;
    }
    if (!mActor->getMapObject() || !mActor->getMapObject()->getLinkData())
        return false;

    sead::FixedSafeString<32> link_name("Anchor");
    sead::FixedSafeString<32> timeline("");
    if (mActor->getSchedule()->mTimelineName == "Meeting") {
        timeline.copy(mActor->getSchedule()->mPreMeetingTimelineName);
        link_name.append(timeline);
    } else {
        timeline.copy(mActor->getSchedule()->mTimelineName);
        link_name.copy(mDestination_s);
    }
    if (rain) {
        timeline.append("_Rain");
        link_name.append("_Rain");
    }

    // ChangeScheduleAnchor stores a timeline prefix followed by ':' and the link's unique name.
    sead::SafeString unique_name;
    if (mNPC->mScheduleAnchorName.startsWith(timeline)) {
        const s32 colon = mNPC->mScheduleAnchorName.findIndex(":");
        if (colon > 0 && colon + 1 < mNPC->mScheduleAnchorName.calcLength())
            unique_name = mNPC->mScheduleAnchorName.getPart(colon + 1);
    }
    auto* anchor = ksys::act::findLinkReferenceObj(mActor, link_name, unique_name, nullptr);
    if (!anchor)
        return false;
    const auto translate = anchor->getTranslate();
    *pos = translate;
    *rot = anchor->getRotate();
    return true;
}

bool NPCMove::applyWeatherASKeyString() {
    const bool rain = act::callIsRainingOrSnowingOrThunderStorm(true) && mHasRainDestination;
    const sead::SafeString emotion = rain ? mNodeParams.mRainEmotion : mNodeParams.mEmotion;
    const bool changed = emotion != mActor->getASList()->getObjectName(55, true);
    mActor->getASList()->goLimpFromHeadShotMaybe(55, emotion, 0);
    mActor->getASList()->goLimpFromHeadShotMaybe(56, emotion, 0);
    return changed;
}

// NON_MATCHING: The transform and ground probe use different stack slots and reuse the yaw
// calculation results in different registers.
void NPCMove::setTransformSnappedToGround() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    const f32 yaw = mDestinationRot.y;
    sead::Matrix34f transform;
    transform.makeSRT(mActor->getScale(), {0.0f, yaw, 0.0f}, mDestinationPos);
    if (!act::isZoraNPC(mActor) || !isSleepSchedule()) {
        sead::Vector3f start, end;
        npc_move::getGroundProbe(start, end, mDestinationPos, yaw);
        ksys::phys::RayCastBodyQuery ray(nullptr, ksys::phys::GroundHit::NPC);
        ksys::phys::enableGroundLayersForRayCast(&ray);
        ray.setStartAndEnd(start, end);
        if (ray.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit;
            ray.getHitPosition(&hit);
            transform.setTranslation({mDestinationPos.x, hit.y, mDestinationPos.z});
        }
    }

    auto* actor = mActor;
    if (actor->isCalc()) {
        controller->setMtxForWarp(transform);
    } else {
        actor->setMtx(transform, true, true);
        actor->onMtxUpdated();
    }
}

inline void NPCMove::setWakeUpAttention(bool enabled) {
    act::setTalkAndLockOnEnabled(mActor, !enabled);
    if (mActor->getAttention()) {
        if (auto* client = mActor->getAttention()->getClientByName("Awake"))
            client->setEnabled(enabled);
        if (auto* client = mActor->getAttention()->getClientByName("AwakeLockOn"))
            client->setEnabled(enabled);
    }
}

void NPCMove::changeToArrived(bool use_posture_wait, bool start_same_as) {
    const bool rain = mHasRainDestination && act::callIsRainingOrSnowingOrThunderStorm(true);
    auto* npc = mNPC;
    npc->mArrivedScheduleName = getName();
    auto* schedule = mActor->getSchedule();
    schedule->mCurrentNodeName = schedule->mTimelineName;
    setWeaponHoldASKeyString(false, rain);
    if (mNPC->mScheduleReturnState == 0) {
        const s32 posture = rain ? mNodeParams.mWaitRainPosture : mNodeParams.mWaitPosture;
        mActor->getASList()->goLimpFromHeadShotMaybe(59, act::getNPCPostureASKeyString(posture), 0);
    }
    setAwarenessMode(false, rain);
    if (mActor->getSchedule()->mDisableMoveNext)
        setNpcThreatReactionEnabledMaybe(mActor, false);

    if ((rain ? mWaitRainASName : mWaitASName).startsWith("Act_Wander")) {
        changeToWander();
        return;
    }

    sead::SafeString as_name = mWaitASName;
    const char* child = "到着";
    if (rain) {
        as_name = mWaitRainASName;
        child = "雨宿り地点に到着";
    } else if (isSleepSchedule() && !(mNPC->mFlags & act::NPC::cFlagAwakened)) {
        if (mNodeParams.mCanBeAwaken == sead::SafeString("True"))
            setWakeUpAttention(true);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::InstEvent);
    }

    if (mReactingToApproach || mTurnToPlayerRequested) {
        as_name = mNodeParams.mReactionToApproachWaitASName;
    } else if (use_posture_wait) {
        const sead::SafeString posture = mActor->getASList()->getObjectName(59, true);
        if (posture == "Sit")
            as_name = "Rest";
        else if (posture == "SitOnObject")
            as_name = "Act_SitChair_Wait";
        else
            as_name = "Wait";
    }

    ksys::act::ai::InlineParamPack params;
    addASParameter(params, "ASName", as_name);
    params.addBool(rain, "IsRainAnchor", -1);
    params.addBool(start_same_as, "IsStartSameAS", -1);
    changeChild(child, &params);
}

void NPCMove::changeToTransitionStandby(const sead::SafeString& as_name, bool keep_reaction) {
    if (!keep_reaction) {
        setWeaponHoldASKeyString(true, false);
        setAwarenessMode(true, false);
    }
    applyWeatherASKeyString();
    mTransitionStandbyPos = mActor->getMtx().getTranslation();
    ksys::act::ai::InlineParamPack params;
    addASParameter(params, "DynASName", as_name);
    changeChild("遷移待機", &params);
}

inline void NPCMove::turnToPlayer() {
    auto direction = act::getPlayerPosition();
    direction -= mActor->getMtx().getTranslation();
    direction.y = 0.0f;
    direction.normalize();
    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, {0.0f, 0.0f, 1.0f}, direction,
                                         sead::Vector3f::ey);
    changeToTurnAround({0.0f, angle * axis.y, 0.0f});
}

// NON_MATCHING: SafeString inlines the empty termination hook on the Turn literal and unrolls the
// comparison differently. The final turn and arrival calls also differ in tail call selection.
void NPCMove::changeToNextStateForDestination() {
    const bool rain = act::callIsRainingOrSnowingOrThunderStorm(true) && mHasRainDestination;
    const bool align = rain ? mNodeParams.mIsRainAlignmentWaitPosition == "True" :
                              mNodeParams.mIsAlignmentWaitPosition == "True";
    const f32 tolerance = align ? 0.3f : 1.5f;
    if ((rain ? mWaitRainASName : mWaitASName).startsWith("Act_Wander") &&
        (mActor->getMtx().getTranslation() - mDestinationPos).length() < 5.0f) {
        changeToWander();
        return;
    }
    if ((mActor->getMtx().getTranslation() - mDestinationPos).length() > tolerance) {
        changeToMoveOrRainShelterMove();
        return;
    }

    const sead::SafeString reaction =
        rain ? mNodeParams.mReactionToApproachRain : mNodeParams.mReactionToApproach;
    const auto player_pos = act::getPlayerPosition();
    if (reaction == sead::SafeString("Turn") &&
        (mActor->getMtx().getTranslation() - player_pos).length() <
            mNodeParams.mReactionToApproachDist) {
        mReactingToApproach = true;
        applyWeatherASKeyString();
        turnToPlayer();
        return;
    }

    const auto front = mActor->getMtx().getBase(2);
    sead::Matrix33f rotation;
    rotation.makeR(mDestinationRot);
    const auto target = rotation * sead::Vector3f::ez;
    const f32 angle = sead::Mathf::atan2(front.cross(target).length(), front.dot(target));
    if (mNPC->mScheduleReturnState <= 0) {
        const bool changed = applyWeatherASKeyString();
        if (angle < sead::Mathf::deg2rad(5.0f))
            changeToArrived(mReactingToApproach, changed);
        else
            changeToTurnAround(mDestinationRot);
        return;
    }

    const s32 delay =
        rain ? mNodeParams.mReturnActionRainTimeAfterTalk : mNodeParams.mReturnActionTimeAfterTalk;
    if (delay == 0) {
        mNPC->mScheduleReturnState = 0;
        if (isSleepSchedule() && mNodeParams.mCanBeAwaken == "True") {
            setWakeUpAttention(true);
            mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        }
        applyWeatherASKeyString();
        if (angle < sead::Mathf::deg2rad(5.0f))
            changeToArrived(false, false);
        else
            changeToTurnAround(mDestinationRot);
    } else {
        if (delay == -1)
            applyWeatherASKeyString();
        mReturnAfterTalkTimer.reset(delay);
        changeToArrived(true, false);
    }
}

// NON_MATCHING: The rotation inputs are loaded in a different order and the final nonzero posture
// test is folded into the return value.
bool NPCMove::isAtDestinationPoseWithPosture() const {
    const auto pos = mActor->getMtx().getTranslation();
    const auto front = mActor->getMtx().getBase(2);
    sead::Matrix33f rotation;
    rotation.makeR(mDestinationRot);
    const auto target = rotation * sead::Vector3f::ez;
    if ((pos - mDestinationPos).length() < 1.0f) {
        const f32 angle = sead::Mathf::atan2(front.cross(target).length(), front.dot(target));
        return angle < sead::Mathf::deg2rad(5.0f) && mNodeParams.mWaitPosture != 0;
    }
    return false;
}

void NPCMove::changeToWakeUp() {
    const sead::SafeString form = "Standing";
    auto* controller = mActor->getCharacterController();
    auto* physics = mActor->getPhysics();
    if (controller && physics) {
        const s32 idx = physics->findFormIdx(form);
        if (idx >= 0)
            controller->setForm(idx);
    }
    setNpcThreatReactionEnabledMaybe(mActor, false);
    if (mNPC->mFlags & act::NPC::cFlagSleepingOnBed) {
        act::ensureActorFreeMovingState(mActor);
        changeChild("ベッドから起きる", nullptr);
    } else {
        changeChild("起きる", nullptr);
    }
}

inline void NPCMove::applyMoveASKeys(bool rain_shelter) {
    mPendingMoveASUpdate = false;
    setWeaponHoldASKeyString(true, rain_shelter);
    mActor->getASList()->goLimpFromHeadShotMaybe(
        59, act::getNPCPostureASKeyString(mNodeParams.mMovePosture), 0);
    applyWeatherASKeyString();
}

// NON_MATCHING: The compiler shares the last two child tests between the rain and clear weather
// paths and assigns different stack slots to the animation parameters and facing vectors.
void NPCMove::calc_() {
    if (!(mDoorSearchDelay.value <= sead::Mathf::epsilon()))
        mDoorSearchDelay.update();
    auto* schedule = mActor->getSchedule();
    auto* controller = mActor->getCharacterController();
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!mNPC || !schedule || !controller || !nav_mesh)
        return;

    if (mHasRainDestination) {
        const bool raining = act::callIsRainingOrSnowingOrThunderStorm(true);
        bool update_anchor = false;
        if (raining && !mIsRaining) {
            update_anchor = isCurrentChild("移動") || isCurrentChild("減速") ||
                            isCurrentChild("アンカー接近") || isCurrentChild("振り返る") ||
                            isCurrentChild("到着") || isCurrentChild("うろつく");
        } else if (!raining && mIsRaining) {
            update_anchor = isCurrentChild("雨宿り地点に移動") || isCurrentChild("減速") ||
                            isCurrentChild("アンカー接近") || isCurrentChild("振り返る") ||
                            isCurrentChild("雨宿り地点に到着") || isCurrentChild("うろつく");
        }
        if (update_anchor) {
            findAnchorTransform(&mDestinationPos, &mDestinationRot, raining);
            mNPC->mArrivedScheduleName = sead::SafeString::cEmptyString;
            mActor->getSchedule()->mCurrentNodeName = sead::SafeString::cEmptyString;
            resetMoveASNames();
            changeToNextStateForDestination();
        }
        mIsRaining = raining;
    }
    if (mOpenDoorAcknowledged) {
        mOpenDoorAcknowledged = false;
        changeAS("OpenDoor", true, 2, 0);
    }
    if (isCurrentChild("移動") || isCurrentChild("雨宿り地点に移動") ||
        isCurrentChild("近傍移動")) {
        if (auto* door = findDoorWithinOpenDistance()) {
            auto& target = door->getTargetLink();
            mOpenDoorSender.setRequester(mActor);
            mOpenDoorSender.sendMessageToProcLink(&target, true);
        }
    } else {
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsNearDoor, false);
    }

    const auto change_to_pause = [this] {
        ksys::act::ai::InlineParamPack params;
        addASParameter(params, "ASName", "Walk");
        changeChild("一時停止", &params);
    };
    const auto has_move_end_event = [this] {
        return mActor->getASList()->invokeSequenceCallback(
            0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true);
    };
    if (isCurrentChild("移動") || isCurrentChild("雨宿り地点に移動")) {
        if (mPendingMoveASUpdate &&
            (act::npcIsPlayingMoveAS(mActor) || getCurrentChild()->isFinished()))
            applyMoveASKeys(mIsRaining);
        if (!getCurrentChild()->isFinished()) {
            if (getCurrentChild()->isFailed())
                change_to_pause();
            return;
        }
        const f32 distance = (mActor->getMtx().getTranslation() - mDestinationPos).length();
        ksys::act::ai::InlineParamPack params;
        params.addVec3(mDestinationPos, "TargetPos", -1);
        const auto current = mActor->getASList()->getCurrentASName(0, 0);
        sead::SafeString as_name = has_move_end_event() ? current : "Move_End";
        const bool align = mIsRaining && mHasRainDestination ?
                               mNodeParams.mIsRainAlignmentWaitPosition == "True" :
                               mNodeParams.mIsAlignmentWaitPosition == "True";
        if (align) {
            mPlayMoveEndOnApproach = false;
            if (distance > 0.5f) {
                mPlayMoveEndOnApproach = true;
                as_name = current;
            }
            if (!act::npcIsPlayingMoveAS(mActor))
                as_name = "Walk";
            addASParameter(params, "ASName", as_name);
            changeChild("アンカー接近", &params);
        } else {
            addASParameter(params, "DynASKeyName", as_name);
            changeChild("減速", &params);
        }
        return;
    }

    const auto is_move_end_finished = [this] {
        return mActor->getASList()->getCurrentASName(0, 0) == "Move_End" &&
               mActor->getASList()->isASFinished(0, 0);
    };
    if (isCurrentChild("減速")) {
        if (is_move_end_finished() || mActor->getASList()->isFrameInRange(0, 0, 0.0f))
            changeToTurnAround(mDestinationRot);
        return;
    }
    if (isCurrentChild("アンカー接近")) {
        const f32 distance = (mActor->getMtx().getTranslation() - mDestinationPos).length();
        if (mPlayMoveEndOnApproach && distance < 0.5f &&
            act::isPosInMtxFrontConeHorizontal(mDestinationPos, mActor->getMtx(),
                                               sead::Mathf::deg2rad(5.0f))) {
            mPlayMoveEndOnApproach = false;
            if (!has_move_end_event())
                changeAS(mMoveEndASName_s.cstr(), true, 0, 0);
        }
        if (is_move_end_finished())
            changeAS("Walk", true, 0, 0);
        if (getCurrentChild()->isFinished()) {
            changeToTurnAround(mDestinationRot);
        } else if (getCurrentChild()->isFailed()) {
            change_to_pause();
        } else if (distance > 3.5f) {
            changeToNextStateForDestination();
        }
        return;
    }

    if (isCurrentChild("到着") || isCurrentChild("雨宿り地点に到着") ||
        isCurrentChild("振り返る")) {
        const auto player_pos = act::getPlayerPosition();
        const sead::SafeString reaction = mIsRaining && mHasRainDestination ?
                                              mNodeParams.mReactionToApproachRain :
                                              mNodeParams.mReactionToApproach;
        if (isOutsideAnchorTerritory()) {
            mActor->getSchedule()->mCurrentNodeName = sead::SafeString::cEmptyString;
            mNPC->mScheduleReturnState = 0;
            if (schedule->mDisableMoveNext)
                changeToStandbyOrNearbyMove();
            else
                changeToNextStateForDestination();
        } else if (isCurrentChild("振り返る")) {
            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed()) {
                if (mReactingToApproach || mTurnToPlayerRequested ||
                    mNPC->mScheduleReturnState == 2)
                    changeToArrived(true, false);
                else
                    changeToArrived(false, applyWeatherASKeyString());
            }
        }

        if ((mActor->getMtx().getTranslation() - player_pos).length() <
                mNodeParams.mReactionToApproachDist &&
            !mReactingToApproach) {
            if (reaction == "Turn") {
                mReactingToApproach = true;
                turnToPlayer();
            } else if (reaction == "Quit") {
                mReactingToApproach = true;
                changeToArrived(true, false);
            }
        }
        if (mNPC->mScheduleReturnState > 0 || mReactingToApproach || mTurnToPlayerRequested) {
            mNPC->mFlags |= 1 << 25;
            mReturnAfterTalkTimer.update();
            if ((mNPC->mScheduleReturnState == 2 &&
                 mReturnAfterTalkTimer.value <= sead::Mathf::epsilon()) ||
                reaction == "Turn" || mTurnToPlayerRequested) {
                if ((isCurrentChild("到着") || isCurrentChild("雨宿り地点に到着")) &&
                    !act::isPosInMtxFrontConeHorizontal(player_pos, mActor->getMtx(),
                                                        sead::Mathf::deg2rad(80.0f)))
                    turnToPlayer();
            }

            bool outside_turn_range = false;
            if (mTurnToPlayerRequested) {
                auto front = sead::Vector3f::ez;
                sead::Matrix33f rotation;
                rotation.makeR(mDestinationRot);
                front = rotation * front;
                outside_turn_range =
                    !act::isHorizontalDirWithinAngle(player_pos, mActor->getMtx().getTranslation(),
                                                     front, sead::Mathf::deg2rad(mTurnHalfAngle));
            }
            const f32 range =
                mNPC->mScheduleReturnState > 0 ? 5.0f : mNodeParams.mReactionToApproachDist + 5.0f;
            bool resume = (mActor->getMtx().getTranslation() - player_pos).length() > range;
            if (!resume && mNPC->mScheduleReturnState > 0)
                resume = mReturnAfterTalkTimer.hasEnded(0.0f);
            if (resume || outside_turn_range) {
                if (isSleepSchedule() && mNodeParams.mCanBeAwaken == "True")
                    setWakeUpAttention(true);
                mNPC->mFlags &= ~act::NPC::cFlagAwakened;
                mNPC->mScheduleReturnState = 0;
                mReactingToApproach = false;
                mTurnToPlayerRequested = false;
                mTurnHalfAngle = 0.0f;
                changeToTurnAround(mDestinationRot);
            }
        }

        // Checking for a wake-up request can consume the pending Awake message.
        if (isSleepSchedule() && !(mNPC->mFlags & act::NPC::cFlagAwakened) &&
            checkWakeUpRequest()) {
            setWakeUpAttention(false);
            mNPC->mFlags |= act::NPC::cFlagAwakened;
            mNPC->mScheduleReturnState = 1;
            if (schedule->mDisableMoveNext) {
                if (auto* awareness = mActor->getAwareness())
                    awareness->disableSensor(2);
                mActor->getASList()->goLimpFromHeadShotMaybe(59, "Sit", 1);
            }
            mActor->getASList()->setObjectStateFlag(66, 32, true, 1);
            mActor->getASList()->setObjectValue(9, 0, getAnchorSleepGetUpDirectionAngle());
            changeChild("身体を起こす", nullptr);
        }
        return;
    }

    if (isCurrentChild("うろつく")) {
        if (mPendingMoveASUpdate && act::npcIsPlayingMoveAS(mActor))
            applyMoveASKeys(false);
        if (getCurrentChild()->isFailed()) {
            mActor->getSchedule()->mCurrentNodeName = sead::SafeString::cEmptyString;
            mNPC->mScheduleReturnState = 0;
            changeToMoveOrRainShelterMove();
        }
        return;
    }
    if (isCurrentChild("近傍移動")) {
        if (mPendingMoveASUpdate &&
            (act::npcIsPlayingMoveAS(mActor) || getCurrentChild()->isFinished()))
            applyMoveASKeys(false);
        if (!getCurrentChild()->isFinished()) {
            if (getCurrentChild()->isFailed())
                change_to_pause();
            return;
        }
        if (mPendingMoveASUpdate)
            applyMoveASKeys(false);
        changeToTransitionStandby(mTransitionStandbyASName, false);
        return;
    }
    if (isCurrentChild("遷移待機")) {
        const auto& player_pos = act::getPlayerPosition();
        const auto pos = mActor->getMtx().getTranslation();
        if (!visibilityCheckMaybe(pos, 1.0f) &&
            sead::Vector2f(pos.x - player_pos.x, pos.z - player_pos.z).length() > 10.0f) {
            setTransformSnappedToGround();
            if (isSleepSchedule()) {
                updateBedFlag();
                applySleepForm();
                mNPC->mFlags &= ~act::NPC::cFlagAwakened;
                mNPC->mFlags |= act::NPC::cFlagAsleep;
            }
            changeToArrived(false, false);
            return;
        }
        const auto current = mActor->getMtx().getTranslation();
        if (sead::Vector2f(mTransitionStandbyPos.x - current.x, mTransitionStandbyPos.z - current.z)
                .length() > *mTerritoryRange_s)
            changeToNearbyMove();
        return;
    }

    if (isCurrentChild("身体を起こす")) {
        if (!getCurrentChild()->isFinished())
            return;
        if (mNPC->mFlags & act::NPC::cFlagAwakened) {
            if (schedule->mDisableMoveNext)
                changeToTransitionStandby("Rest", true);
            else
                changeToArrived(true, false);
            return;
        }
        if (!isAtDestinationPoseWithPosture()) {
            changeToWakeUp();
            return;
        }
    } else if (isCurrentChild("ベッドから起きる") || isCurrentChild("起きる")) {
        if (!mActor->getASList()->isASFinished(0, 0))
            return;
        if (act::isActorInFreeMovingState(mActor))
            act::ensureActorInAirState(mActor);
        if (mActor->getASList()->isObjectState(66, 31) &&
            mActor->getASList()->getCurrentASName(0, 0) != "Sleep_GetupEd") {
            if (act::isBgGroundHit(mActor, false))
                changeAS("Sleep_GetupEd", false, 0, 0);
            return;
        }
    } else if (isCurrentChild("一時停止")) {
        if (getCurrentChild()->isFinished()) {
            if (schedule->mDisableMoveNext)
                changeToStandbyOrNearbyMove();
            else
                changeToNextStateForDestination();
        } else if (getCurrentChild()->isFailed()) {
            changeChild("何もしない", nullptr);
        }
        return;
    } else {
        // The final lookup still queries the current child and its name in the idle state.
        isCurrentChild("何もしない");
        return;
    }
    act::setTalkAndLockOnEnabled(mActor, true);
    mNPC->mFlags &= ~act::NPC::cFlagAsleep;
    setNpcThreatReactionEnabledMaybe(mActor, true);
    mActor->getASList()->setObjectStateFlag(66, 32, false, 1);
    changeToNextStateForDestination();
}

void NPCMove::setWeaponHoldASKeyString(bool moving, bool rain_shelter) {
    if (mIsStrangeBeacon && !isSleepSchedule() && !mNPC->mArrivedScheduleName.isEmpty())
        return;

    sead::SafeString equipment;
    if (moving && mNPC->mArrivedScheduleName.isEmpty())
        equipment = mNodeParams.mMoveEquipment;
    else
        equipment = rain_shelter ? mNodeParams.mWaitRainEquipment : mNodeParams.mWaitEquipment;
    if (equipment == "Hold") {
        mNPC->mWeaponEquipState = 0;
        act::npcSetWeaponProfileASKey(mActor);
    } else if (equipment == "Equip") {
        mNPC->mWeaponEquipState = 1;
        mActor->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    } else if (equipment == "Invisible") {
        mNPC->mWeaponEquipState = 2;
        mActor->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    }
}

void NPCMove::changeToTurnAround(const sead::Vector3f& rotation) {
    const sead::SafeString as_name = mReactingToApproach || mTurnToPlayerRequested ?
                                         mNodeParams.mReactionToApproachTurnASName :
                                         "Turn";
    ksys::act::ai::InlineParamPack params;
    params.addVec3(mActor->getMtx().getTranslation(), "TargetPos", -1);
    params.addVec3(rotation, "TargetRot", -1);
    addASParameter(params, "DynASName", as_name);
    changeChild("振り返る", &params);
}

void NPCMove::changeToMoveOrRainShelterMove() {
    mPendingMoveASUpdate = true;
    setAwarenessMode(true, false);
    mActor->getSchedule()->mCurrentNodeName = sead::SafeString::cEmptyString;

    sead::SafeString as_name = mMoveASName;
    const char* child = "移動";
    if (act::callIsRainingOrSnowingOrThunderStorm(true)) {
        if (shouldRunToSleepInRain()) {
            as_name = mMoveRainASName;
        } else if (mHasRainDestination) {
            if (act::callIsRainingOrSnowingOrThunderStorm(false))
                as_name = mMoveRainASName;
            child = "雨宿り地点に移動";
        }
    }

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mDestinationPos, "TargetPos", -1);
    addASParameter(params, "DynASKeyName", as_name);
    changeChild(child, &params);
}

void NPCMove::changeToNearbyMove() {
    mPendingMoveASUpdate = true;
    setAwarenessMode(true, false);
    sead::SafeString as_name = mMoveASName;
    if (act::callIsRainingOrSnowingOrThunderStorm(true) && shouldRunToSleepInRain())
        as_name = mMoveRainASName;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mDestinationPos, "TargetPos", -1);
    addASParameter(params, "DynASKeyName", as_name);
    changeChild("近傍移動", &params);
}

void NPCMove::leave_() {
    auto* schedule = mActor->getSchedule();
    if (mNPC && schedule) {
        if (mActor->getRootAi()->isActorGoingBackToRootAi() ||
            mActor->getRootAi()->getRootAiFlags().isOnBit(5)) {
            mNPC->mScheduleReturnState = 0;
        } else {
            if (schedule->mTimelineName != getName()) {
                mNPC->mScheduleReturnState = 0;
                if ((isCurrentChild("到着") || isCurrentChild("身体を起こす")) && isSleepSchedule())
                    mNPC->mFlags |= act::NPC::cFlagAsleep;
            }
            setWakeUpAttention(false);
        }
        mActor->updateTalkAndLockOnAttention();
        mTurnToPlayerRequested = false;
        mTurnHalfAngle = 0.0f;
    }
    if (mDoorSearchDelay.value <= sead::Mathf::epsilon())
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsNearDoor, false);
}

void NPCMove::loadParams_() {
    getStaticParam(&mTerritoryRange_s, "TerritoryRange");
    getStaticParam(&mDestination_s, "Destination");
    getStaticParam(&mMoveEndASName_s, "MoveEndASName");
}

// NON_MATCHING: The rotation vector passed to changeToTurnAround occupies a different stack slot.
bool NPCMove::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x08000078) {
        mTurnToPlayerRequested = true;
        if (const auto* half_angle = static_cast<const f32*>(message.getUserData()))
            mTurnHalfAngle = *half_angle;

        turnToPlayer();
    }
    return !mAwakeBinder.mReceived && mAwakeBinder.receive(message);
}

bool NPCMove::handleAck_(const ksys::MessageAck& ack) {
    if (!mOpenDoorSender.handleAck(ack) || !ack.isSuccess())
        return false;
    mOpenDoorAcknowledged = true;
    return true;
}

void NPCMove::setAwarenessMode(bool moving, bool rain_shelter) {
    setNpcThreatReactionEnabledMaybe(mActor, true);
    mNPC->mFlags &= ~(1 << 8);
    mNPC->mScheduleReactionEnabled = true;
    auto* awareness = mActor->getAwareness();
    if (awareness)
        awareness->enableSensor(2);

    s32 type;
    if (sead::SafeString(getName()) == "Meeting")
        type = mNodeParams.mMeetingReactionType;
    else if (rain_shelter)
        type = mNodeParams.mWaitRainReactionType;
    else
        type = moving ? mNodeParams.mMoveReactionType : mNodeParams.mWaitReactionType;

    switch (type) {
    case 1:
        mNPC->mScheduleReactionEnabled = false;
        break;
    case 2:
        mNPC->mFlags &= ~(1 << 7);
        mNPC->mScheduleReactionEnabled = false;
        if (awareness)
            awareness->disableSensor(2);
        break;
    case 3:
        mNPC->mFlags |= 1 << 8;
        break;
    case 5:
        mNPC->mFlags &= ~(1 << 7);
        if (awareness)
            awareness->disableSensor(2);
        break;
    case 6:
        mNPC->mScheduleReactionEnabled = false;
        mNPC->mFlags |= 1 << 8;
        break;
    }
    mNPC->mScheduleReactionType = type;
}

// NON_MATCHING: The secondary proximity threshold of 4.0 is materialized directly instead of
// being read from a separate constant.
ksys::act::AwarenessSource* NPCMove::findDoorWithinOpenDistance() {
    using Flag = ksys::act::Actor::ActorFlag;
    if (mDoorSearchDelay.value <= sead::Mathf::epsilon())
        mActor->setFlag(Flag::IsNearDoor, false);
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return nullptr;

    IsDoorSearchTargetFilter filter;
    f32 open_distance = 5.0f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (auto* param = global->getGlobalParam())
            open_distance = param->mNPCOpenDoorDistance.ref();
    }
    if (auto* door = awareness->getSourcePool().getNextSource(&filter)) {
        if (door->getDistance() < open_distance) {
            mActor->setFlag(Flag::IsNearDoor, true);
            return door;
        }
        // Proximity alone can set the flag even when the NPC cannot open the door yet.
        if (door->getDistance() <= 4.0f)
            mActor->setFlag(Flag::IsNearDoor, true);
    }
    return nullptr;
}

void NPCMove::changeToWander() {
    mPendingMoveASUpdate = true;
    setAwarenessMode(true, false);
    const bool rain = act::callIsRainingOrSnowingOrThunderStorm(true) && mHasRainDestination;
    const sead::SafeString as_name = rain ? mWaitRainASName : mWaitASName;
    ksys::act::ai::InlineParamPack params;
    addASParameter(params, "WaitASName", as_name);
    params.addVec3(mDestinationPos, "BasisPos", -1);
    changeChild("うろつく", &params);
}

NPCMove::AttentionBinder::~AttentionBinder() = default;

}  // namespace uking::ai
