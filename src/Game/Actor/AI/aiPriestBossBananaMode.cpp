#include "Game/Actor/AI/aiPriestBossBananaMode.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::ai {

// NON_MATCHING: codegen only. The member initialisers are emitted in a different order (the banana
// mode sender's payload is written before the base sender's acknowledgement flag) and the object
// pointer is held in a different callee-saved register; the stores and their values match.
PriestBossBananaMode::PriestBossBananaMode(const InitArg& arg)
    : PriestBoss(arg), mMessageSender(*arg.actor) {}

PriestBossBananaMode::~PriestBossBananaMode() = default;

bool PriestBossBananaMode::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

void PriestBossBananaMode::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getPriestBossMetaAIUnit()->mTargetActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&getPriestBossMetaAIUnit()->mTargetActorLink, &accessor);
        accessor.getActorMtx().getTranslation(mTargetPos);
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    pack.addActor(getPriestBossMetaAIUnit()->mTargetActorLink, "TargetActor", -1);
    changeChild("バナナ夢中", &pack);
    mFlags.set(Flag::Changeable);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (getPriestBossMetaAIUnit()) {
        if (getPriestBossMetaAIUnit()->acquireActor(&accessor))
            mDestTransceiverId = *accessor.getMessageTransceiverId();
    }

    mMessageSender.mPayload.mLock.lock();
    mMessageSender.mPayload.mCommand = 2;
    mMessageSender.mPayload.mFlag = true;
    mMessageSender.mPayload.mLock.unlock();
    mMessageSender.sendMessage(mDestTransceiverId, true);

    mMessageFlags.makeAllZero();
    const f32 time_up_frames = *mTimeUpFrames_s;
    if (time_up_frames > 0.0f) {
        mTimer.value = time_up_frames;
        mTimer.previous_value = time_up_frames;
    }
}

// NON_MATCHING: the final bit test emits the two (commutative) operands of the AND in the opposite
// order; the instruction sequence is otherwise identical.
void PriestBossBananaMode::leave_() {
    PriestBoss::leave_();

    mMessageSender.mPayload.mLock.lock();
    mMessageSender.mPayload.mCommand = 0;
    mMessageSender.mPayload.mLock.unlock();
    mMessageSender.sendMessage(mDestTransceiverId, true);

    if (sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild())) {
        if (mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentStartCommand)))
            mActor->resetConnectedCalcChild(false);
    }

    *mReturnFromBananaMode_a = true;
}

// NON_MATCHING: codegen only. The compiler keeps the flag-bit temporaries in separate stack slots
// instead of reusing one, which enlarges the frame, and it emits the (commutative) operands of the
// AND/OR ending each flag test in the opposite order. The control flow and all calls match.
void PriestBossBananaMode::calc_() {
    using MetaFlag = uking::act::PriestBossMetaAIUnit::Flag;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("バナナ夢中") ||
            mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentHealCommand))) {
            setFinished();
        } else {
            changeChild("解除", nullptr);
        }
        return;
    }

    if (!isCurrentChild("バナナ夢中")) {
        if (!mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentReleaseCommand))) {
            mMessageSender.mPayload.mLock.lock();
            mMessageSender.mPayload.mCommand = 2;
            mMessageSender.mPayload.mFlag = false;
            mMessageSender.mPayload.mLock.unlock();
            mMessageSender.sendMessage(mDestTransceiverId, true);
            *mMessageFlags.getPtr() |= 1 << MessageFlag(MessageFlag::HasSentReleaseCommand);
        }
        return;
    }

    if (*mTimeUpFrames_s > 0.0f) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon() &&
            !mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentStartCommand))) {
            changeChild("解除", nullptr);
        }
    }

    if (!mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentHealCommand)) &&
        mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasReceivedAck))) {
        if (!getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::IsBananaMode))) {
            if (sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild())) {
                if (mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentStartCommand)))
                    mActor->resetConnectedCalcChild(false);
            }
            changeChild("解除", nullptr);
            return;
        }
    }

    if (getPriestBossMetaAIUnit()->mFlags.isOnBit(MetaFlag(MetaFlag::HasBaitItem))) {
        if (mActor->getASList()->x(0x45, nullptr, 0, 0, &ksys::as::startASCallback1, 0, true)) {
            mMessageSender.mPayload.mLock.lock();
            mMessageSender.mPayload.mCommand = 1;
            mMessageSender.mPayload.mFlag = true;
            mMessageSender.mPayload.mLock.unlock();
            mMessageSender.sendMessage(mDestTransceiverId, true);
            *mMessageFlags.getPtr() |= 1 << MessageFlag(MessageFlag::HasSentStartCommand);
        } else if (mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentStartCommand)) &&
                   !mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentHealCommand)) &&
                   mActor->getConnectedCalcChild() == nullptr) {
            changeChild("解除", nullptr);
            return;
        }
    } else if (!mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentHealCommand)) &&
               !mMessageFlags.isOnBit(MessageFlag(MessageFlag::HasSentStartCommand))) {
        changeChild("解除", nullptr);
    } else if (mActor->getASList()->x(0x43, nullptr, 0, 0, &ksys::as::startASCallback1, 0, true)) {
        mMessageSender.mPayload.mLock.lock();
        mMessageSender.mPayload.mCommand = 2;
        mMessageSender.mPayload.mFlag = false;
        mMessageSender.mPayload.mLock.unlock();
        mMessageSender.sendMessage(mDestTransceiverId, true);
        *mMessageFlags.getPtr() |= 1 << MessageFlag(MessageFlag::HasSentHealCommand);
        *mMessageFlags.getPtr() |= 1 << MessageFlag(MessageFlag::HasSentReleaseCommand);

        if (s32* life = mActor->getLife()) {
            const s32 heal = *mHealAmount_s;
            const s32 max_life = mActor->getMaxLife();
            *life += heal;
            if (*life > max_life)
                *life = max_life;
            else if (*life < 0)
                *life = 0;
        }
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&getPriestBossMetaAIUnit()->mTargetActorLink, &accessor) &&
        accessor.hasProc()) {
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);
        const f32 dy = pos.y - mActor->getMtx().getTranslation().y;
        if (accessor.isStopFromStopTimer() || sead::Mathf::abs(dy) > 2.5f) {
            changeChild("解除", nullptr);
        } else {
            getCurrentChild()->setDynamicParam(pos, "TargetPos");
            getCurrentChild()->setDynamicParam(getPriestBossMetaAIUnit()->mTargetActorLink,
                                               "TargetActor");
        }
    }
}

void PriestBossBananaMode::loadParams_() {
    PriestBoss::loadParams_();
    getStaticParam(&mHealAmount_s, "HealAmount");
    getStaticParam(&mTimeUpFrames_s, "TimeUpFrames");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossBananaMode::handleAck_(const ksys::MessageAck& message) {
    if (message.getType().value != cMessageType)
        return false;

    *mMessageFlags.getPtr() |= 1 << MessageFlag(MessageFlag::HasReceivedAck);
    return true;
}

}  // namespace uking::ai
