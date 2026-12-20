#include "Game/Actor/AI/aiPriestBossGiantStageRotate.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// The children this AI switches between: rotate the room, then wait for the room to report that
// it has finished rotating.
static constexpr const char* cChildStart = "開始";
static constexpr const char* cChildWaitRotateDone = "回転終了待機";

PriestBossGiantStageRotate::PriestBossGiantStageRotate(const InitArg& arg)
    : PriestBoss(arg), mRoomRotateSender(&getActor()->getMessageTransceiver()),
      mIronBallCtrlSender(*getActor()), mIronBallStateMaybeSender(*getActor()) {}

// NON_MATCHING: the original inlines
// MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() into this
// destructor; that destructor is defined out of line, so this one calls it instead. Codegen only.
PriestBossGiantStageRotate::~PriestBossGiantStageRotate() = default;

bool PriestBossGiantStageRotate::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

void PriestBossGiantStageRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    mMessageState = 0;
    if (!*mSendOnThrowASEvent_s)
        sendStartMessageMaybe();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    if (*mIsUseStartAction_s)
        changeChild(cChildStart, &pack);
    else
        changeChild(cChildWaitRotateDone, &pack);
}

// NON_MATCHING: pure codegen difference. The request branches are laid out in a different order,
// the direction computation's loads are scheduled differently and the two rotation components are
// stored one at a time instead of with a single combined store. The same values are computed and
// the same message is sent.
void PriestBossGiantStageRotate::sendStartMessageMaybe() {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit || !unit->mFlags.isOnBit(MetaFlag(MetaFlag::HasBattleArea)))
        return;

    s32 command = -1;
    const s32 request = *mSendCommand_s;
    if (request == 0) {
        sead::Vector3f dir = *getEnemyTargetPos(getActor()) - getActor()->getMtx().getTranslation();
        dir.y = 0;
        dir.normalize();
        mRoomRotateTarget.x = dir.x * sRoomRotateRadius + sRoomRotateCenter.x;
        mRoomRotateTarget.y = dir.z * sRoomRotateRadius + sRoomRotateCenter.z;

        mRoomRotateSender.mPayload.lock.lock();
        mRoomRotateSender.mPayload.flag = 0;
        mRoomRotateSender.mPayload.command = 0;
        mRoomRotateSender.mPayload.rotation = mRoomRotateTarget;
        mRoomRotateSender.mPayload.lock.unlock();
        command = 0;
    } else if (request == 1) {
        mRoomRotateSender.mPayload.lock.lock();
        mRoomRotateSender.mPayload.flag = 0;
        mRoomRotateSender.mPayload.command = 2;
        mRoomRotateSender.mPayload.lock.unlock();
        command = 2;
    } else if (request == 2) {
        mRoomRotateSender.mPayload.lock.lock();
        mRoomRotateSender.mPayload.flag = 0;
        mRoomRotateSender.mPayload.command = 1;
        mRoomRotateSender.mPayload.lock.unlock();
        command = 1;
    }

    if (command >= 0)
        mMessageState |= 1 << command;

    mRoomRotateSender.sendMessage(unit->mBossBattleRoomTransceiverId, true);
}

// NON_MATCHING: pure codegen difference. This build reserves a slightly larger stack frame and
// places the per-entry accessor at a higher offset than the original, which reuses the bottom of
// the frame for it. The message-state bit indices are also coloured into different slots and the
// commutative bit tests are emitted with their operands swapped. The same branches, payload stores
// and messages happen in the same order.
void PriestBossGiantStageRotate::sendFinishMessagesMaybe() {
    auto* unit = getPriestBossMetaAIUnit();
    ksys::act::ActorLinkConstDataAccess accessor;
    if (unit->acquireActor(&accessor)) {
        if (mMessageState & (1 << int(MessageState(MessageState::FinishCommand4)))) {
            mRoomRotateSender.mPayload.lock.lock();
            mRoomRotateSender.mPayload.flag = 0;
            mRoomRotateSender.mPayload.command = 4;
            mRoomRotateSender.mPayload.rotation = mRoomRotateTarget;
            mRoomRotateSender.mPayload.lock.unlock();
        } else if (mMessageState & (1 << int(MessageState(MessageState::FinishCommand5)))) {
            mRoomRotateSender.mPayload.lock.lock();
            mRoomRotateSender.mPayload.flag = 0;
            mRoomRotateSender.mPayload.command = 5;
            mRoomRotateSender.mPayload.lock.unlock();

            for (s32 i = 0; i < 8; ++i) {
                ksys::act::ActorLinkConstDataAccess entry;
                if (unit->acquireEntryActor(i + 0xb, &entry)) {
                    mIronBallCtrlSender.mPayload.mLock.lock();
                    mIronBallCtrlSender.mPayload.mCommand = 1;
                    mIronBallCtrlSender.mPayload.mPos = sead::Vector3f::zero;
                    mIronBallCtrlSender.mPayload.mLock.unlock();
                    mIronBallCtrlSender.sendMessage(*entry.getMessageTransceiverId(), false);
                }
            }
        } else if (mMessageState & (1 << int(MessageState(MessageState::FinishCommand6)))) {
            mRoomRotateSender.mPayload.lock.lock();
            mRoomRotateSender.mPayload.flag = 0;
            mRoomRotateSender.mPayload.command = 6;
            mRoomRotateSender.mPayload.lock.unlock();
        }

        mRoomRotateSender.sendMessageToAccessor(accessor, true);
    }

    setFinished();
}

void PriestBossGiantStageRotate::sendLeaveMessageMaybe() {
    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    unit->acquireEntryActor(1, &accessor);
    if (!accessor.hasProc())
        return;

    // The original keeps this temporary 8-byte aligned when passing it to the helper.
    alignas(8) s32 value = 0;
    uking::act::storeValueAndIndexUnderSpinLock(&mIronBallStateMaybeSender, &value, -1);
    mIronBallStateMaybeSender.sendMessage(*accessor.getMessageTransceiverId(), true);
}

// NON_MATCHING: pure codegen difference. This build reserves a slightly larger stack frame,
// colours the message-state bit-index temporaries differently and schedules the loads of the
// state byte differently; the reported command is not spilled to the bottom of the frame as in the
// original. The commutative bit tests are emitted with their operands swapped. The same
// expressions are evaluated and the same calls are made.
void PriestBossGiantStageRotate::calc_() {
    PriestBoss::calc_();

    if (mRoomRotateReceiver.mReceived) {
        const u32 command = mRoomRotateReceiver.getCommand();
        switch (command) {
        case 3:
            mMessageState |= 1 << int(MessageState(MessageState::FinishCommand4));
            break;
        case 5:
            mMessageState |= 1 << int(MessageState(MessageState::FinishCommand5));
            [[fallthrough]];
        case 6:
            mMessageState |= 1 << int(MessageState(MessageState::FinishCommand6));
            break;
        default:
            break;
        }

        mRoomRotateReceiver.mReceived = false;
        mRoomRotateReceiver.mLink.reset();
        mRoomRotateReceiver.resetPayload();
    }

    if (*mSendOnThrowASEvent_s &&
        getActor()->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                        &ksys::as::getASEventForFirstSlot, 0, true))
        sendStartMessageMaybe();

    ActionBase* child = getCurrentChild();
    if (!child)
        return;

    child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");

    if (isCurrentChild(cChildStart)) {
        if (!child->isFinished() && !child->isFailed())
            return;

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild(cChildWaitRotateDone, &pack);
        return;
    }

    if (!isCurrentChild(cChildWaitRotateDone))
        return;

    if ((mMessageState & (1 << int(MessageState(MessageState::FinishCommand5)))) ||
        (mMessageState & (1 << int(MessageState(MessageState::FinishCommand4)))) ||
        (mMessageState & (1 << int(MessageState(MessageState::FinishCommand6))))) {
        sendFinishMessagesMaybe();
        setFinished();
    }
}

// NON_MATCHING: pure codegen difference. The original keeps the sender pointer in a second
// callee-saved register and spills the message-state bit indices to the bottom of the frame, while
// this build uses a scratch register and different slots, and materialises one command number
// without the original's dead store. The same tests are evaluated in the same order and the same
// payload stores and message send happen.
void PriestBossGiantStageRotate::leave_() {
    PriestBoss::leave_();
    sendLeaveMessageMaybe();

    if (!(mMessageState & (1 << int(MessageState(MessageState::RequestCommand1)))) &&
        !(mMessageState & (1 << int(MessageState(MessageState::RequestCommand0)))) &&
        !(mMessageState & (1 << int(MessageState(MessageState::RequestCommand2)))))
        return;

    if (mMessageState & (1 << int(MessageState(MessageState::LeaveAcknowledged))))
        return;

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    mRoomRotateSender.mPayload.lock.lock();
    mRoomRotateSender.mPayload.flag = 0;
    mRoomRotateSender.mPayload.command = 1;
    mRoomRotateSender.mPayload.lock.unlock();
    mRoomRotateSender.sendMessage(unit->mBossBattleRoomTransceiverId, false);
}

// NON_MATCHING: pure codegen difference. The two return blocks are laid out in the opposite
// order, so the test on the receiver's result branches to the true block instead of falling
// through into it; the instructions, the instruction count and the behaviour are identical.
bool PriestBossGiantStageRotate::handleMessage_(const ksys::Message& message) {
    if (!mRoomRotateReceiver.mReceived && (mRoomRotateReceiver.receive(message) & 1))
        return true;

    return false;
}

bool PriestBossGiantStageRotate::handleAck_(const ksys::MessageAck& ack) {
    if (!mRoomRotateSender.handleAck(ack))
        return false;

    mMessageState |= 1 << int(MessageState(MessageState::LeaveAcknowledged));
    return true;
}

void PriestBossGiantStageRotate::loadParams_() {
    PriestBoss::loadParams_();
    getStaticParam(&mSendCommand_s, "SendCommand");
    getStaticParam(&mSendOnThrowASEvent_s, "SendOnThrowASEvent");
    getStaticParam(&mIsUseStartAction_s, "IsUseStartAction");
}

}  // namespace uking::ai
