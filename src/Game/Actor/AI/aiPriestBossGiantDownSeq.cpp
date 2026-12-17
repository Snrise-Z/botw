#include "Game/Actor/AI/aiPriestBossGiantDownSeq.h"

#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

// The children this AI switches between while the giant falls, lies on the ground and recovers.
static constexpr const char* cChildInAir = "空中";
static constexpr const char* cChildFall = "落下";
static constexpr const char* cChildDown = "ダウン";
static constexpr const char* cChildRecover = "復帰";

PriestBossGiantDownSeq::PriestBossGiantDownSeq(const InitArg& arg)
    : PriestBoss(arg), mRoomRotateSender(&getActor()->getMessageTransceiver()) {}

PriestBossGiantDownSeq::~PriestBossGiantDownSeq() = default;

bool PriestBossGiantDownSeq::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

// NON_MATCHING: pure codegen difference. The original passes the character controller state through
// a stack slot before comparing it with the hovering state, and it keeps a dead stack temporary (a
// zero word that is stored and reloaded right before the value is replaced by the command number)
// ahead of the room rotate payload write. This build compares the state directly and materialises
// the command number without the temporary. The same values are written in the same order and the
// same calls are made.
void PriestBossGiantDownSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    mHasSentMessage = false;
    mReceivedAck = false;
    getActor()->getMtx().getTranslation(mStartPos);

    if (auto* unit = getPriestBossMetaAIUnit()) {
        mRoomRotateSender.mPayload.lock.lock();
        mRoomRotateSender.mPayload.flag = 0;
        mRoomRotateSender.mPayload.command = 1;
        mRoomRotateSender.mPayload.lock.unlock();
        mRoomRotateSender.sendMessage(unit->mBossBattleRoomTransceiverId, true);
        mHasSentMessage = true;
    }

    auto* cc = getActor()->getCharacterController();
    // If the giant is still hovering in the air, or it may not recover from a previous knock-down,
    // the whole sequence starts over with the "in the air" child.
    if (cc->getState() == s32(ksys::act::MotionType::Hover) || !*mRecoverIfAlreadyDown_s) {
        changeChild(cChildInAir);
        return;
    }

    // The giant is no longer being moved by the AI until it has landed.
    *mIsActive_a = false;
    if (!cc->isOnGround()) {
        changeChild(cChildInAir);
        return;
    }

    // If the giant is already playing the animation it is supposed to play when it hits the
    // ground, it has been downed before and can lie down right away.
    if (getActor()->getASList()->getCurrentASName(0, 0) == mHitGroundASName_s)
        changeChild(cChildDown);
    else
        changeChild(cChildRecover);
}

// NON_MATCHING: pure codegen difference. The original keeps a dead stack temporary (a zero word
// that is stored and reloaded right before the value is replaced by the command number) ahead of
// the room rotate payload write; this build materialises the command number without it. Everything
// else, including the order of the payload stores, is the same.
void PriestBossGiantDownSeq::leave_() {
    PriestBoss::leave_();

    // Resend the command if it was sent but never acknowledged, so that the boss battle room is
    // left in the rotated state it was asked for.
    if (!mHasSentMessage || mReceivedAck)
        return;

    if (!getPriestBossMetaAIUnit())
        return;

    mRoomRotateSender.mPayload.lock.lock();
    mRoomRotateSender.mPayload.flag = 0;
    mRoomRotateSender.mPayload.command = 1;
    mRoomRotateSender.mPayload.lock.unlock();
    mRoomRotateSender.sendMessage(getPriestBossMetaAIUnit()->mBossBattleRoomTransceiverId, false);
}

void PriestBossGiantDownSeq::replyRoomRotateDone() {
    mRoomRotateReceiver.mReceived = false;
    mRoomRotateReceiver.mLink.reset();
    (&mRoomRotateReceiver)->resetPayload();

    auto* unit = getPriestBossMetaAIUnit();
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!unit->acquireActor(&accessor))
        return;

    mRoomRotateSender.mPayload.lock.lock();
    mRoomRotateSender.mPayload.flag = 0;
    mRoomRotateSender.mPayload.command = 5;
    mRoomRotateSender.mPayload.lock.unlock();
    mRoomRotateSender.sendMessageToAccessor(accessor, true);
}

void PriestBossGiantDownSeq::calc_() {
    PriestBoss::calc_();

    if (isFinished() || isFailed())
        return;

    if (mRoomRotateReceiver.mReceived)
        replyRoomRotateDone();

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (isCurrentChild(cChildInAir)) {
        if (!getActor()->getASList()->invokeSequenceCallback(0x38, nullptr, 0, 0,
                                                             &ksys::as::startASCallback1, 0, true))
            return;

        uking::act::setPriestBossFreeMoving(false, getActor());
        *mIsActive_a = false;
        changeChild(cChildFall);
    } else if (isCurrentChild(cChildFall)) {
        if (!getActor()->getCharacterController()->isOnGround())
            return;

        changeChild(cChildDown);
    } else if (isCurrentChild(cChildDown)) {
        if (!child->isFinished())
            return;

        if (*mIsUseRecover_s)
            changeChild(cChildRecover);
        else
            setFinished();
    } else if (isCurrentChild(cChildRecover)) {
        if (getActor()->getASList()->invokeSequenceCallback(0x44, nullptr, 0, 0,
                                                            &ksys::as::startASCallback1, 0, true)) {
            uking::act::setPriestBossFreeMoving(true, getActor());
            *mIsActive_a = true;
            *mDestinationPos_a = mStartPos;
        }

        if (child->isFinished() || child->isFailed())
            setFinished();
    }
}

// NON_MATCHING: pure codegen difference. The two return blocks are laid out in the opposite order,
// so the test on the receiver's result branches to the true block instead of falling through into
// it; the instructions, the instruction count and the behaviour are identical.
bool PriestBossGiantDownSeq::handleMessage_(const ksys::Message& message) {
    if (!mRoomRotateReceiver.mReceived && (mRoomRotateReceiver.receive(message) & 1))
        return true;

    return false;
}

bool PriestBossGiantDownSeq::handleAck_(const ksys::MessageAck& ack) {
    if (!mRoomRotateSender.handleAck(ack))
        return false;

    mReceivedAck = true;
    return true;
}

void PriestBossGiantDownSeq::loadParams_() {
    PriestBoss::loadParams_();
    getStaticParam(&mRecoverIfAlreadyDown_s, "RecoverIfAlreadyDown");
    getStaticParam(&mIsUseRecover_s, "IsUseRecover");
    getStaticParam(&mHitGroundASName_s, "HitGroundASName");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

}  // namespace uking::ai
