#include "Game/Actor/AI/aiNPCHorseRideWait.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

// Commands sent to the horse the NPC is riding.
constexpr u32 cSetTargetPosMessage = 0x03800004;
constexpr u32 cTurnMessage = 0x03800005;
constexpr u32 cStopMessage = 0x03800007;
constexpr u32 cSetGearMessage = 0x0380000b;
constexpr u32 cMoveToDetectedMessage = 0x0380000f;

// Notifications sent by the horse back to the NPC.
constexpr u32 cMoveToFinishedMessage = 0x03800023;
constexpr u32 cDetectedMessage = 0x03800027;
constexpr u32 cLostTargetMessage = 0x03800028;

}  // namespace

NPCHorseRideWait::NPCHorseRideWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCHorseRideWait::~NPCHorseRideWait() = default;

bool NPCHorseRideWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the logic is identical. The compiler computes the rotation matrix and the
// direction product with the same arithmetic but in a different order and register set, uses the
// other encoding for the reach-distance floating-point branch, and copies the target position with
// individual word stores instead of a doubleword store followed by a word store.
void NPCHorseRideWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mArrived = false;

    if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor)) {
        auto* target = npc->getRideTarget();
        if (!target) {
            setFailed();
        } else {
            mTargetPosMessage.mTarget = target->mPos;

            // The target stores its rotation as Euler angles; only the yaw is used to face the
            // horse towards the target.
            sead::Matrix33f rotation;
            rotation.makeR(sead::Vector3f(0.0f, target->mRot.y, 0.0f));
            mTargetDirectionMessage.mTarget = sead::Vector3f::ez;
            mTargetDirectionMessage.mTarget.mul(rotation);
        }
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - mTargetPosMessage.mTarget.x;
    const f32 dz = actor_pos.z - mTargetPosMessage.mTarget.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) >= 4.0f) {
        changeToMove();
        return;
    }

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(cTurnMessage), &mTargetDirectionMessage,
                                     true);
        }
    }
    changeToArrived();
}

// NON_MATCHING: the message type temporary is assigned a different stack slot (the original
// reserves an unused slot next to it); every instruction is otherwise identical.
void NPCHorseRideWait::leave_() {
    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)) ||
        mActor->getRootAi()->getRootAiFlags().isOnBit(5)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(cStopMessage), mActor, true);
        }
    } else if (auto* schedule = mActor->getSchedule()) {
        schedule->mCurrentNodeName = "";
    }
}

// NON_MATCHING: identical logic and calls; the compiler lays out the "look at the horse" branch
// body after the function's main body instead of letting it fall through, uses the other encoding
// for the reach-distance floating-point branch, orders the target position stores differently, and
// assigns the temporaries different stack slots.
void NPCHorseRideWait::calc_() {
    // While the NPC has a mount, keep the Talk/LockOn attention enabled unless the horse is
    // galloping at the highest gear.
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
            const s32 gear = accessor.getRideGearMaybe();
            if (gear < 3)
                mActor->updateTalkAndLockOnAttention();
            else
                ksys::act::setEnabledTalkAndLockOn(mActor, false);
        }
    }

    if (mDetected) {
        changeAS("Face_C_Detect", true, 1, 0);
    } else {
        auto* ride_info = mActor->getRideInfo();
        if (!ride_info->mRiddenActorLink.isAccessingSpecifiedProcUnsafe(ride_info->mOwner)) {
            if (auto* horse = sead::DynamicCast<ksys::act::Actor>(
                    ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner))) {
                uking::act::updateNpcRiderFaceFromHorseAS(mActor, horse);
            }
        }
    }

    if (isCurrentChild("移動")) {
        if (mArrived) {
            mArrived = false;

            {
                ksys::act::ActorLinkConstDataAccess accessor;
                if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
                    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                             ksys::MessageType(cTurnMessage),
                                             &mTargetDirectionMessage, true);
                }
            }
            changeToArrived();

            if (mDetected)
                return;
        }
    } else if (isCurrentChild("到着")) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPosMessage.mTarget.x;
        const f32 dz = actor_pos.z - mTargetPosMessage.mTarget.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) >= 4.0f)
            changeToMove();
    }

    if (mDetected)
        return;

    sead::Vector3f target_pos;
    if (findDetectedActorPos(3, &target_pos)) {
        mDetected = true;

        {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
                mTargetPosMessage.mTarget = target_pos;
                mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                         ksys::MessageType(cMoveToDetectedMessage),
                                         &mTargetPosMessage, true);
            }
        }
    }
}

// NON_MATCHING: the original unswitches the null-output test into two copies of the search loop;
// this build keeps a single loop and writes the result vector with combined stores.
bool NPCHorseRideWait::findDetectedActorPos(s32 terror, sead::Vector3f* out) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    if (!awareness->getSensor(2))
        return false;

    const s32 num_sources = awareness->getSensor(2)->getSourcePool().getNumSources();
    if (num_sources <= 0)
        return false;

    const f32 terror_f = static_cast<f32>(terror);
    for (s32 i = 0; i < num_sources; ++i) {
        auto* source = awareness->getSensor(2)->getSourcePool().getSource(i);
        if (source && source->getTerrorLevel() >= terror_f) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (out && ksys::act::acquireActor(&source->getTargetLink(), &accessor)) {
                const sead::Vector3f& pos = accessor.getActorMtx().getTranslation();
                out->set(pos.x, pos.y, pos.z);
                return true;
            }
        }
    }
    return false;
}

void NPCHorseRideWait::changeToMove() {
    if (auto* schedule = mActor->getSchedule())
        schedule->mCurrentNodeName = "";

    mGear = 1;

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(cSetGearMessage),
                                     reinterpret_cast<void*>(static_cast<intptr_t>(mGear)), true);
        }
    }

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mActor->getRideInfo()->mRiddenActorLink, &accessor)) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(cSetTargetPosMessage), &mTargetPosMessage,
                                     true);
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(static_cast<f32>(mGear), "GearSpeed", -1);
    changeChild("移動", &pack);
}

void NPCHorseRideWait::changeToArrived() {
    if (auto* schedule = mActor->getSchedule())
        schedule->mCurrentNodeName = schedule->mTimelineName;

    mGear = 0;

    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(static_cast<f32>(mGear), "GearSpeed", -1);
    changeChild("到着", &pack);
}

bool NPCHorseRideWait::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (msg == nullptr || !isCurrentChild("移動"))
        return false;

    if (msg->getType().value == cMoveToFinishedMessage) {
        mArrived = true;
        return true;
    }
    if (msg->getType().value == cDetectedMessage) {
        mDetected = true;
        return false;
    }
    if (msg->getType().value == cLostTargetMessage) {
        mDetected = false;
        changeToMove();
        return true;
    }
    return false;
}

void NPCHorseRideWait::loadParams_() {}

}  // namespace uking::ai
