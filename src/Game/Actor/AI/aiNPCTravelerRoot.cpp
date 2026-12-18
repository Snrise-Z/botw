#include "Game/Actor/AI/aiNPCTravelerRoot.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/NPC/actTravelerRouteMover.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/World/worldActorWorldInfo.h"

namespace uking::ai {

namespace {

// Message that (re)starts the countdown the "Timeline" state runs while the NPC is riding.
constexpr u32 cSetRideTimerMessage = 0x08000077;
// Message that asks the actor the NPC is riding to chase the NPC.
constexpr u32 cChaseMessage = 0x03800008;

}  // namespace

NPCTravelerRoot::NPCTravelerRoot(const InitArg& arg) : NPCRoot(arg), mTimer(-1.0f, -1.0f, 0.0f) {}

NPCTravelerRoot::~NPCTravelerRoot() = default;

bool NPCTravelerRoot::init_(sead::Heap* heap) {
    if (!NPCRoot::init_(heap))
        return false;

    mNpc = sead::DynamicCast<uking::act::NPC>(mActor);
    return true;
}

// NON_MATCHING: the compiler encodes the terror-level comparison as "greater than 2" instead of
// "greater or equal to 3" and allocates a few registers differently (it reloads the NPC pointer
// instead of keeping it live); the logic is identical.
void NPCTravelerRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // Warp horses always start in their rest state.
    if ((mActor->getRootAi()->getI() & 0xfffffffe) == 8) {
        NPCRoot::resetAttackedState();
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(true, "IsWarpHorse", -1);
        changeChild("Rest", &pack);
        mIsResting = true;
        return;
    }

    if (auto* ride_info = mActor->getRideInfo(); ride_info && (ride_info->mRideState & 1)) {
        NPCRoot::resetAttackedState();
        if (*mIsRiderChangableAction_s) {
            changeToDefaultState();
            return;
        }
        changeChild("Ride", nullptr);
        return;
    }

    if (mIsResting) {
        // The NPC may only keep resting while it is in its ordinary state and not too terrified.
        if (!mNpc || mNpc->mState != 4 || mNpc->mTerrorLevel < 3) {
            NPCRoot::resetAttackedState();
            sead::Vector3f pos;
            mActor->getHomePos(&pos);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(pos, "TargetPos", -1);
            changeChild("ReturnRestPos", &pack);
            return;
        }
    } else {
        // Refresh the cached entry point of the route point the NPC is currently on.
        auto* schedule = mActor->getSchedule();
        if (schedule && !schedule->mMoveNodeName.isEmpty() && mNpc) {
            auto* mover = mNpc->mTravelerRouteMover;
            if (mover && mover->hasRail()) {
                mNpc->mRouteEntryPoint.copy(sead::SafeString(mover->getEntryPointName(mActor)));
            }
        }
    }

    NPCRoot::enter_(params);
}

// NON_MATCHING: the compiler evaluates the rain/timer condition with a different combination of
// short-circuit branches and schedules the timer and weather-flag loads around the weather query
// differently; the logic and the values computed are identical.
void NPCTravelerRoot::calc_() {
    if (isCurrentChild("Timeline")) {
        auto* schedule = mActor->getSchedule();
        if (schedule && !schedule->mMoveNodeName.isEmpty()) {
            mTimer.update();
            const bool raining = uking::act::callIsRainingOrSnowingOrThunderStorm(false);
            if ((mTimer.value <= sead::Mathf::epsilon() && !raining) ||
                (!schedule->mCurrentNodeName.isEmpty() &&
                 (mActor->getWorldInfo()->getStateFlags().getDirect() & 8) == 0 && raining)) {
                schedule->mMoveNodeName = sead::SafeString::cEmptyString;
                if (mNpc)
                    mNpc->mRideTarget = nullptr;
            }
        }
    }

    // While the NPC is riding, nothing else is updated.
    if (auto* ride_info = mActor->getRideInfo(); ride_info && (ride_info->mRideState & 1))
        return;

    if (isCurrentChild("Terror")) {
        auto* child = getCurrentChild();
        if ((child->isFinished() || child->isFailed()) && mIsResting) {
            sead::Vector3f pos;
            mActor->getHomePos(&pos);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(pos, "TargetPos", -1);
            changeChild("ReturnRestPos", &pack);
            return;
        }
    }

    if (isCurrentChild("ReturnRestPos")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addBool(false, "IsWarpHorse", -1);
            changeChild("Rest", &pack);

            bool sent = false;
            if (mNpc && mNpc->mRideActorLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mNpc->mRideActorLink, &accessor);
                mChaseMessage.lock.lock();
                mChaseMessage.target.acquire(mActor, false);
                mChaseMessage.distance = 0.5f;
                sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                 ksys::MessageType(cChaseMessage), &mChaseMessage);
                mChaseMessage.lock.unlock();
                sent = true;
            }
            if (sent)
                return;
        }
    }

    NPCRoot::calc_();
}

// NON_MATCHING: the compiler lays out the early "return true" block on the other side of the
// branch; the logic is identical.
bool NPCTravelerRoot::handleMessage_(const ksys::Message& message) {
    if (NPCRoot::handleMessage_(message))
        return true;

    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check. Reading the pointer through an empty
    // asm block defeats that assumption.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getType().value != cSetRideTimerMessage)
        return false;

    const auto* data = static_cast<const f32*>(msg->getUserData());
    if (!data)
        return false;

    mTimer.reset(*data);
    return true;
}

void NPCTravelerRoot::changeToDefaultState() {
    // Warp horses go back to their rest state.
    if ((mActor->getRootAi()->getI() & 0xfffffffe) == 8) {
        NPCRoot::resetAttackedState();
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(true, "IsWarpHorse", -1);
        changeChild("Rest", &pack);
        mIsResting = true;
        return;
    }

    if (auto* ride_info = mActor->getRideInfo(); ride_info && (ride_info->mRideState & 1)) {
        NPCRoot::resetAttackedState();
        if (*mIsRiderChangableAction_s)
            changeChild("Timeline", nullptr);
        else
            changeChild("Ride", nullptr);
        return;
    }

    if (!mIsResting) {
        NPCRoot::changeToDefaultState();
        return;
    }

    NPCRoot::resetAttackedState();
    sead::Vector3f pos;
    mActor->getHomePos(&pos);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("ReturnRestPos", &pack);
}

void NPCTravelerRoot::onPreDelete() {
    uking::act::setAttackedNpcSavedIfRewarded(mActor);
    uking::act::setAttackedNpcSetSavedFlag(mActor, false);
    NPCRoot::onPreDelete();
}

bool NPCTravelerRoot::hasPreDeleteCb() {
    return true;
}

void NPCTravelerRoot::leave_() {
    NPCRoot::leave_();
}

void NPCTravelerRoot::loadParams_() {
    NPCRoot::loadParams_();
    getStaticParam(&mIsRiderChangableAction_s, "IsRiderChangableAction");
}

}  // namespace uking::ai
