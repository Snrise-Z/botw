#include "Game/Actor/AI/aiNPCWander.h"

#include "Game/Actor/AI/aiNPCMoveUtils.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpc.h"

namespace uking::ai {

using npc_move::addASParameter;

NPCWander::NPCWander(const InitArg& arg) : NPCScheduleMove(arg) {}

NPCWander::~NPCWander() = default;

bool NPCWander::init_(sead::Heap* heap) {
    if (!NPCScheduleMove::init_(heap))
        return false;
    mNPC = sead::DynamicCast<act::NPC>(mActor);
    if (mNPC)
        mRailMover = &mNPC->mRailMover;
    return true;
}

static void snapToGround(ksys::act::Actor* actor, sead::Vector3f& pos, f32 yaw) {
    if (act::isZoraNPC(actor))
        return;

    sead::Vector3f start, end;
    npc_move::getGroundProbe(start, end, pos, yaw);

    ksys::phys::RayCastBodyQuery ray(nullptr, ksys::phys::GroundHit::NPC);
    ksys::phys::enableGroundLayersForRayCast(&ray);
    ray.setStartAndEnd(start, end);
    if (ray.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        sead::Vector3f hit;
        ray.getHitPosition(&hit);
        pos.y = hit.y;
    }
}

inline void NPCWander::getUp() {
    setNpcThreatReactionEnabledMaybe(mActor, false);
    changeStandingOrCrouchingForm(false);
    if (mNPC->mFlags & act::NPC::cFlagSleepingOnBed) {
        act::ensureActorFreeMovingState(mActor);
        changeChild("ベッドから起きる", nullptr);
    } else {
        changeChild("起きる", nullptr);
    }
}

// NON_MATCHING: The nearest point scan loads the position components in a different order. The
// rain target, ground probe and initial transform use different temporaries.
void NPCWander::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCScheduleMove::enter_(params);
    auto* schedule = mNPC ? mActor->getSchedule() : nullptr;
    auto* rail = schedule ? getWanderRail() : nullptr;
    if (!rail || !mRailMover) {
        changeChild("何もしない", nullptr);
        setFailed();
        return;
    }

    mHasRainDestination = ksys::act::findLinkReferenceObj(mActor, mRainDestination_s, "", nullptr);
    if (mMoveASKeyName.isEmpty() && mActor->getSchedule())
        mMoveASKeyName = mActor->getSchedule()->mNodeParams.mMoveToAnchorASName;
    mNPC->mArrivedScheduleName = "";
    schedule->mCurrentNodeName = "";
    schedule->mIsInitialNode = true;

    if (!mRailMover->hasRail() || mRailMover->getRail() != rail)
        mRailMover->setRail(rail, 0.0f);
    if (mNPC->mFlags & act::NPC::cFlagWanderPathIndexSet) {
        if (auto* current = mActor->getSchedule())
            mMoveASKeyName = current->mNodeParams.mMoveToAnchorASName;
        mNPC->mFlags &= ~act::NPC::cFlagWanderPathIndexSet;
    } else if (*mIsPathRest_d) {
        const auto* npc = mActor->getParam()->getRes().mGParamList->getNpc();
        const sead::SafeString flag = npc->mChangeSearchModeFlagName.ref();
        if (flag.isEmpty() || !ksys::gdt::getBoolByKey(flag)) {
            if (auto* current = mActor->getSchedule())
                mMoveASKeyName = current->mNodeParams.mMoveToAnchorASName;
            if (auto* path = mRailMover->getRail()) {
                const auto pos = mActor->getMtx().getTranslation();
                const s32 count = path->getNumPoints();
                f32 nearest = sead::Mathf::maxNumber();
                s32 index = -1;
                for (s32 i = 0; i < count; ++i) {
                    const f32 distance = (pos - path->getPointTranslate(i)).length();
                    if (distance < nearest) {
                        nearest = distance;
                        index = i;
                    }
                }
                // Point zero keeps the current progress if the mover was already on this path.
                if (index > 0)
                    mRailMover->setRail(path, index);
            }
        }
    }

    if (!mActor->isCalc() && mActor->isRegisteredVillager()) {
        if (act::isActorInFreeMovingState(mActor))
            act::ensureActorInAirState(mActor);
        changeStandingOrCrouchingForm(false);
        mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        mNPC->mFlags &= ~act::NPC::cFlagAsleep;
    }
    if (mNPC->mFlags & act::NPC::cFlagAwakened) {
        if (auto* controller = mActor->getCharacterController())
            controller->setMotionType(ksys::act::MotionType::Hover);
        act::setTalkAndLockOnEnabled(mActor, false);
        mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        getUp();
        return;
    }
    if (mNPC->mFlags & act::NPC::cFlagAsleep) {
        mNPC->mFlags &= ~act::NPC::cFlagAwakened;
        setNpcThreatReactionEnabledMaybe(mActor, false);
        act::setTalkAndLockOnEnabled(mActor, false);
        mActor->getASList()->setObjectValue(9, 0, getAnchorSleepGetUpDirectionAngle());
        changeChild("身体を起こす", nullptr);
        return;
    }

    mIsRaining = act::callIsRainingOrSnowingOrThunderStorm(true);
    const bool shelter = mIsRaining && mHasRainDestination;
    bool near_shelter = false;
    bool waiting = false;
    if (!mActor->isCalc() && mActor->isRegisteredVillager()) {
        if (shelter) {
            const auto pos = mActor->getMtx().getTranslation();
            near_shelter = (pos - getMoveTarget()).length() < 2.0f;
        } else {
            waiting =
                processPassedRailPoints(mRailMover->getStartProgress(), mRailMover->getProgress(),
                                        mRailMover->getDirection(), mRailMover->isClosed());
        }
    }

    if ((!mActor->isCalc() && !mActor->isRegisteredVillager()) || near_shelter) {
        sead::Vector3f pos;
        f32 yaw;
        if (shelter) {
            pos = getMoveTarget();
            auto* obj = ksys::act::findLinkReferenceObj(mActor, mRainDestination_s, "", nullptr);
            yaw = obj ? obj->getRotate().y : sead::Vector3f::zero.y;
        } else {
            pos = rail->calcTranslate(0.0f);
            yaw = rail->getPointRotate(0).y;
        }
        snapToGround(mActor, pos, yaw);
        sead::Matrix34f mtx;
        mtx.makeSRT(mActor->getScale(), {0.0f, yaw, 0.0f}, pos);
        auto* actor = mActor;
        actor->setMtx(mtx, true, true);
        actor->onMtxUpdated();
        setWeaponHoldASKeyString(true, shelter);
        setPostureASKeyString(true, shelter);
        setAwarenessMode(true, shelter);
        setWeatherEmotion();
    }
    if (shelter)
        updateRainShelterDestination();
    else if (!waiting)
        changeToMove();
}

ksys::map::Rail* NPCWander::getWanderRail() const {
    if (mRailUniqueName_s == "Wander1") {
        // The first path has a name only when a second path is linked.
        if (ksys::map::findLinkedRail(mActor, "Wander2"))
            return ksys::map::findLinkedRail(mActor, "Wander");
        return ksys::map::findLinkedRail(mActor, 0);
    }
    if (mRailUniqueName_s == "Wander2")
        return ksys::map::findLinkedRail(mActor, "Wander2");
    return nullptr;
}

inline void NPCWander::waitForFrames(ksys::act::ai::InlineParamPack& params) {
    params.addInt(s32(mWaitFrame), "DynWaitFrame", -1);
    addASParameter(params, "DynASName", mWaitASKeyName);
    changeChild("指定フレーム待機", &params);
}

inline void NPCWander::waitForAS(ksys::act::ai::InlineParamPack& params) {
    addASParameter(params, "DynASKeyName", mWaitASKeyName);
    changeChild("待機", &params);
}

inline void NPCWander::approachRailPoint(s32 index) {
    mTargetPos = mRailMover->getRail()->calcTranslate(index);
    mTargetRot = mRailMover->getRail()->getPointRotate(index);
    changeToMoveToRailPoint();
}

// NON_MATCHING: The direction test and index bounds are combined differently, with different
// stack slots for the wait parameters and point keys.
bool NPCWander::processPassedRailPoints(f32 start, f32 end, f32 direction, bool closed) {
    const s32 count = mRailMover->getRail()->getNumPoints();
    if (end < start && closed) {
        // A wrap processes both spans for their side effects but does not report a wait.
        processPassedRailPoints(start, count - 1, 1.0f, false);
        processPassedRailPoints(0.0f, end, 1.0f, false);
        return false;
    }

    const bool forward = direction > 0.0f;
    const s32 first = s32(forward ? start + 1.0f : start);
    const s32 last = forward ? s32(end) : (end == 0.0f ? 0 : s32(end + 1.0f));
    const s32 step = forward ? 1 : -1;
    bool wait = false;
    for (s32 i = first; forward ? i <= last : last <= i; i += step) {
        f32 frames = 0.0f;
        sead::SafeString wait_as;
        sead::SafeString move_as;
        sead::SafeString on_flag;
        sead::SafeString off_flag;
        bool adjust = false;
        if (mRailMover->getRail()) {
            frames = mRailMover->getRail()->getPointWaitFrame(i);
            wait_as = mRailMover->getRail()->getPointWaitASKeyName(i);
            move_as = mRailMover->getRail()->getPointMoveASKeyName(i);
            on_flag = mRailMover->getRail()->getPointOnFlagName(i);
            off_flag = mRailMover->getRail()->getPointOffFlagName(i);
            adjust = mRailMover->getRail()->shouldAdjustPosAndDirToPoint(i);
        }

        if (frames > 0.0f) {
            mWaitASKeyName = wait_as.isEmpty() ? "Wait" : wait_as;
            mWaitFrame = frames;
            if (adjust) {
                approachRailPoint(i);
            } else {
                ksys::act::ai::InlineParamPack params;
                waitForFrames(params);
            }
            wait = true;
        } else if (!wait_as.isEmpty()) {
            mWaitASKeyName = wait_as;
            mWaitFrame = 0.0f;
            if (adjust) {
                approachRailPoint(i);
            } else if (!mWaitASKeyName.isEmpty()) {
                ksys::act::ai::InlineParamPack params;
                waitForAS(params);
                wait = true;
            }
        }

        if (!move_as.isEmpty())
            mMoveASKeyName = move_as;
        if (!on_flag.isEmpty())
            ksys::gdt::Manager::instance()->setBoolNoCheck(true, on_flag);
        if (!off_flag.isEmpty())
            ksys::gdt::Manager::instance()->setBoolNoCheck(false, off_flag);
    }
    return wait;
}

void NPCWander::setWeaponHoldASKeyString(bool moving, bool rain_shelter) {
    act::NPC* npc;
    ksys::act::Schedule* schedule;
    if (!npc_move::getNpcAndSchedule(*this, npc, schedule))
        return;

    const auto& node = schedule->mNodeParams;
    sead::SafeString equipment;
    if (rain_shelter)
        equipment = node.mWaitRainEquipment;
    else
        equipment = moving ? node.mMoveEquipment : node.mWaitEquipment;
    if (equipment == "Hold") {
        npc->mWeaponEquipState = 0;
        act::npcSetWeaponProfileASKey(mActor);
    } else if (equipment == "Equip") {
        npc->mWeaponEquipState = 1;
        mActor->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    } else if (equipment == "Invisible") {
        npc->mWeaponEquipState = 2;
        mActor->getASList()->goLimpFromHeadShotMaybe(44, "", 0);
    }
}

inline const sead::Vector3f& NPCWander::getMoveTarget() const {
    if (mHasRainDestination && mIsRaining) {
        if (auto* obj = ksys::act::findLinkReferenceObj(mActor, mRainDestination_s, "", nullptr))
            return obj->getTranslate();
    }
    return mRailMover->getCurrentPosition();
}

inline void NPCWander::setWeatherEmotion() {
    const auto& node = mActor->getSchedule()->mNodeParams;
    const bool rain = act::callIsRainingOrSnowingOrThunderStorm(true) && mHasRainDestination;
    const sead::SafeString emotion = rain ? node.mRainEmotion : node.mEmotion;
    mActor->getASList()->goLimpFromHeadShotMaybe(55, emotion, 0);
    mActor->getASList()->goLimpFromHeadShotMaybe(56, emotion, 0);
}

inline void NPCWander::setRainShelterTarget() {
    mTargetPos = getMoveTarget();
    auto* obj = ksys::act::findLinkReferenceObj(mActor, mRainDestination_s, "", nullptr);
    mTargetRot = obj ? obj->getRotate() : sead::Vector3f::zero;
}

inline f32 NPCWander::getHorizontalDistanceToTarget() const {
    const auto pos = mActor->getMtx().getTranslation();
    return sead::Vector2f(pos.x - mTargetPos.x, pos.z - mTargetPos.z).length();
}

// NON_MATCHING: The target vector is copied in different groups and the rotation and facing
// calculation use different registers.
void NPCWander::updateRainShelterDestination() {
    setRainShelterTarget();
    const auto& node = mActor->getSchedule()->mNodeParams;
    const f32 range = node.mIsAlignmentWaitPosition == "True" ? 0.3f : 1.5f;
    if (getHorizontalDistanceToTarget() > range) {
        changeToMoveToRainShelter();
        return;
    }

    setWeatherEmotion();
    const auto front = mActor->getMtx().getBase(2);
    sead::Matrix33f rotation;
    rotation.makeR(mTargetRot);
    const auto target = rotation * sead::Vector3f::ez;
    const f32 angle = sead::Mathf::atan2(front.cross(target).length(), front.dot(target));
    if (angle < sead::Mathf::deg2rad(5.0f))
        changeToRainShelter();
    else
        changeToTurnToFace();
}

inline sead::SafeString NPCWander::getMoveASName() const {
    sead::SafeString key = sead::SafeString::cEmptyString;
    if (mActor->getSchedule()) {
        if (mIsRaining && act::callIsRainingOrSnowingOrThunderStorm(false))
            key = mActor->getSchedule()->mNodeParams.mMoveToAnchorRainASName;
        else
            key = mMoveASKeyName;
    }
    if (!key.isEmpty())
        return key;
    return mIsRaining ? mRainASKeyName_s : mNormalASKeyName_s;
}

// NON_MATCHING: The target selection shares the vector copy across the rail and linked object
// paths, with different stack slots for the dynamic parameters.
void NPCWander::changeToMove() {
    mPendingMoveASUpdate = true;
    setAwarenessMode(true, false);
    ksys::act::ai::InlineParamPack params;
    const auto target = getMoveTarget();
    params.addVec3(target, "TargetPos", -1);
    addASParameter(params, "DynASKeyName", getMoveASName());
    changeChild("移動", &params);
}

// NON_MATCHING: The shelter and rail target loads are grouped differently, and the advance
// decision and animation parameter packs use different registers and stack slots.
void NPCWander::calc_() {
    NPCScheduleMove::calc_();
    if (isFailed() || !mNPC)
        return;

    if (mPendingMoveASUpdate && act::npcIsPlayingMoveAS(mActor)) {
        mPendingMoveASUpdate = false;
        setWeaponHoldASKeyString(true, false);
        setPostureASKeyString(true, false);
        setWeatherEmotion();
    }

    if (mHasRainDestination) {
        const bool raining = act::callIsRainingOrSnowingOrThunderStorm(true);
        if (raining && !mIsRaining) {
            if (isCurrentChild("移動") || isCurrentChild("レール点に移動") ||
                isCurrentChild("減速") || isCurrentChild("アンカー接近") ||
                isCurrentChild("振り向く") || isCurrentChild("指定フレーム待機") ||
                isCurrentChild("待機")) {
                mIsRaining = raining;
                changeToMoveToRainShelter();
            }
        } else if (!raining && mIsRaining) {
            if (isCurrentChild("雨宿り地点に移動") || isCurrentChild("減速") ||
                isCurrentChild("アンカー接近") || isCurrentChild("振り向く") ||
                isCurrentChild("雨宿り")) {
                mIsRaining = raining;
                mNPC->mIsAtRainAnchor = false;
                changeToMove();
            }
        }
        mIsRaining = raining;
    }

    if (isCurrentChild("移動") || isCurrentChild("雨宿り地点に移動"))
        sendMessageToDoorWithinOpenDistance();
    else
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsNearDoor, false);

    if (isCurrentChild("待機") || isCurrentChild("指定フレーム待機")) {
        if (getCurrentChild()->isFinished())
            changeToMove();
        return;
    }

    if (isCurrentChild("雨宿り")) {
        if (!mIsRaining) {
            changeToMove();
        } else {
            const auto pos = mActor->getMtx().getTranslation();
            if ((pos - getMoveTarget()).squaredLength() >= 2.25f)
                changeToMoveToRainShelter();
        }
        return;
    }

    const auto pauseIfFailed = [this] {
        if (getCurrentChild()->isFailed()) {
            ksys::act::ai::InlineParamPack params;
            addASParameter(params, "ASName", "Walk");
            changeChild("一時停止", &params);
        }
    };
    if (isCurrentChild("移動")) {
        const auto current = mActor->getASList()->getCurrentASName(0, 0);
        if (current.findIndex("Walk") != -1 || current.findIndex("Run") != -1) {
            if (mActor->getASList()->getCurrentASName(0, 0).findIndex("Swim") == -1)
                changeAS(mMoveASKeyName.cstr(), true, 0, 0);
        }

        const auto* nav = mActor->getNavMeshCharacter();
        bool advance = nav && nav->getState() == 2;
        if (!advance) {
            const auto& target = mRailMover->getCurrentPosition();
            const auto pos = mActor->getMtx().getTranslation();
            advance =
                sead::Vector2f(target.x - pos.x, target.z - pos.z).length() < *mGoalDistance_s;
        }
        if (advance) {
            const s32 direction = mRailMover->getDirection();
            const bool reversed = advanceRailAndReverseAtEnd();
            if (auto* character = mActor->getNavMeshCharacter())
                character->setGoalPos(mRailMover->getCurrentPosition());
            getCurrentChild()->setDynamicParam(mRailMover->getCurrentPosition(), "TargetPos");

            // The final point of an open rail is part of the preceding segment.
            s32 start = s32(mRailMover->getStartProgress());
            const s32 end = s32(mRailMover->getProgress());
            if (!mRailMover->isClosed() && start == mRailMover->getRail()->getNumPoints() - 1)
                --start;
            if (reversed || start != end) {
                processPassedRailPoints(mRailMover->getStartProgress(), mRailMover->getProgress(),
                                        direction, mRailMover->isClosed());
            }
        }
        pauseIfFailed();
        return;
    }

    const auto has_move_end_event = [this] {
        return mActor->getASList()->invokeSequenceCallback(
            0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true);
    };
    if (isCurrentChild("雨宿り地点に移動")) {
        if (!mIsRaining) {
            changeToMove();
            return;
        }
        if (!getCurrentChild()->isFinished()) {
            pauseIfFailed();
            return;
        }
        setRainShelterTarget();
        const f32 distance = getHorizontalDistanceToTarget();
        ksys::act::ai::InlineParamPack params;
        params.addVec3(mTargetPos, "TargetPos", -1);
        const auto current = mActor->getASList()->getCurrentASName(0, 0);
        sead::SafeString as_name = has_move_end_event() ? current : "Move_End";
        if (mActor->getSchedule()->mNodeParams.mIsAlignmentWaitPosition == "True") {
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
            changeAS("Move_End", false, 0, 0);
            addASParameter(params, "DynASKeyName", as_name);
            changeChild("減速", &params);
        }
        return;
    }

    if (isCurrentChild("レール点に移動")) {
        if (getCurrentChild()->isFinished()) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(mTargetPos, "TargetPos", -1);
            changeChild("減速", &params);
        } else {
            pauseIfFailed();
        }
        return;
    }

    const auto is_move_end_finished = [this] {
        return mActor->getASList()->getCurrentASName(0, 0) == "Move_End" &&
               mActor->getASList()->isASFinished(0, 0);
    };
    if (isCurrentChild("減速")) {
        if (is_move_end_finished() || mActor->getASList()->isFrameInRange(0, 0, 0.0f))
            changeToTurnToFace();
        return;
    }

    if (isCurrentChild("アンカー接近")) {
        const f32 distance = getHorizontalDistanceToTarget();
        if (distance < 0.5f && mPlayMoveEndOnApproach &&
            act::isPosInMtxFrontConeHorizontal(mTargetPos, mActor->getMtx(),
                                               sead::Mathf::deg2rad(5.0f))) {
            mPlayMoveEndOnApproach = false;
            if (!has_move_end_event())
                changeAS("Move_End", false, 0, 0);
        }
        if (is_move_end_finished())
            changeAS("Walk", true, 0, 0);
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeToTurnToFace();
        else if (distance > 3.5f)
            updateRainShelterDestination();
        return;
    }

    if (isCurrentChild("振り向く")) {
        if (!getCurrentChild()->isFinished())
            return;
        if (mHasRainDestination && mIsRaining) {
            changeToRainShelter();
        } else if (mWaitFrame > 0.0f) {
            ksys::act::ai::InlineParamPack params;
            waitForFrames(params);
        } else if (!mWaitASKeyName.isEmpty()) {
            ksys::act::ai::InlineParamPack params;
            waitForAS(params);
        }
        return;
    }

    if (isCurrentChild("身体を起こす")) {
        if (getCurrentChild()->isFinished())
            getUp();
        return;
    }

    if (isCurrentChild("ベッドから起きる") || isCurrentChild("起きる")) {
        if (!mActor->getASList()->isASFinished(0, 0))
            return;
        if (act::isActorInFreeMovingState(mActor))
            act::ensureActorInAirState(mActor);
        if (mActor->getASList()->isObjectState(66, 31) &&
            mActor->getASList()->getCurrentASName(0, 0) != "Sleep_GetupEd") {
            if (act::isBgGroundHit(mActor, false))
                mActor->getASList()->startAnimationMaybe(-1.0f, -1.0f, "Sleep_GetupEd", 0, 0, true);
            return;
        }
        setNpcThreatReactionEnabledMaybe(mActor, true);
        act::setTalkAndLockOnEnabled(mActor, true);
        mNPC->mFlags &= ~act::NPC::cFlagAsleep;
        mActor->getASList()->setObjectStateFlag(66, 32, false, 1);
    } else if (isCurrentChild("一時停止")) {
        if (!getCurrentChild()->isFinished()) {
            if (getCurrentChild()->isFailed())
                changeChild("何もしない", nullptr);
            return;
        }
    } else {
        return;
    }

    if (mHasRainDestination && act::callIsRainingOrSnowingOrThunderStorm(true))
        updateRainShelterDestination();
    else
        changeToMove();
}

// NON_MATCHING: The target selection shares the vector copy across the rail and linked object
// paths, with different stack slots for the dynamic parameters.
void NPCWander::changeToMoveToRainShelter() {
    mPendingMoveASUpdate = true;
    setPostureASKeyString(true, false);
    setAwarenessMode(true, false);
    ksys::act::ai::InlineParamPack params;
    const auto target = getMoveTarget();
    params.addVec3(target, "TargetPos", -1);
    addASParameter(params, "DynASKeyName", getMoveASName());
    changeChild("雨宿り地点に移動", &params);
}

bool NPCWander::advanceRailAndReverseAtEnd() {
    const auto& move = mActor->getASList()->getAnimDrivenMoveVec();
    sead::Vector2f delta(move.x, move.z);
    if (mActor->isUMii())
        delta *= mActor->getUMiiMoveScale();
    f32 distance = delta.length();
    if (distance < sead::Mathf::epsilon())
        distance = 0.05f;
    mRailMover->advance(distance * *mRailUpdateDistRate_s);

    if (mRailMover->getRail()->isClosed())
        return false;
    const f32 progress = mRailMover->getProgress();
    if (progress == 0.0f || progress == mRailMover->getRail()->getNumPoints() - 1.0f) {
        mRailMover->setDirection(-mRailMover->getDirection());
        return true;
    }
    return false;
}

void NPCWander::changeToTurnToFace() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(mActor->getMtx().getTranslation(), "TargetPos", -1);
    params.addVec3(mTargetRot, "TargetRot", -1);
    changeChild("振り向く", &params);
}

void NPCWander::changeToRainShelter() {
    setWeaponHoldASKeyString(false, true);
    setPostureASKeyString(false, true);
    setAwarenessMode(false, true);
    mNPC->mIsAtRainAnchor = true;

    sead::SafeString as_name = "Wait";
    if (auto* schedule = mActor->getSchedule()) {
        if (!schedule->mNodeParams.mWaitAnchorRainASName.isEmpty())
            as_name = schedule->mNodeParams.mWaitAnchorRainASName;
    }
    ksys::act::ai::InlineParamPack params;
    addASParameter(params, "DynASName", as_name);
    changeChild("雨宿り", &params);
}

void NPCWander::changeToMoveToRailPoint() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(mTargetPos, "TargetPos", -1);
    addASParameter(params, "DynASKeyName", mMoveASKeyName);
    changeChild("レール点に移動", &params);
}

void NPCWander::leave_() {
    NPCScheduleMove::leave_();
}

void NPCWander::loadParams_() {
    NPCScheduleMove::loadParams_();
    getStaticParam(&mRainWaitTime_s, "RainWaitTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRailUpdateDistRate_s, "RailUpdateDistRate");
    getStaticParam(&mRainDestination_s, "RainDestination");
    getStaticParam(&mNormalASKeyName_s, "NormalASKeyName");
    getStaticParam(&mRainASKeyName_s, "RainASKeyName");
    getStaticParam(&mRailUniqueName_s, "RailUniqueName");
    getDynamicParam(&mIsPathRest_d, "IsPathRest");
}

}  // namespace uking::ai
