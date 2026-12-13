#include "Game/Actor/Action/actionEnemyFortressChatTalk.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiRegistedActorUnit.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::action {

EnemyFortressChatTalk::EnemyFortressChatTalk(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EnemyFortressChatTalk::~EnemyFortressChatTalk() = default;

bool EnemyFortressChatTalk::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: clang devirtualises the resetPayload calls to direct calls instead of dispatching
// through the receivers' vtable.
void EnemyFortressChatTalk::enter_(ksys::act::ai::InlineParamPack* params) {
    mRemainingTries = *mTryNum_s;
    mIsSuccess = false;
    mIsReady = true;

    mReply.reset();
    mReply.resetPayload();

    mBreakOff.reset();
    mBreakOff.resetPayload();

    mTimeoutTimer = static_cast<f32>(*mTimeOut_s);
}

void EnemyFortressChatTalk::leave_() {
    ksys::act::ai::Action::leave_();
}

void EnemyFortressChatTalk::loadParams_() {
    getStaticParam(&mTryNum_s, "TryNum");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mTimeOut_s, "TimeOut");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

void EnemyFortressChatTalk::calc_() {
    if (!mTargetActor_d->hasProcInCalcState() || mBreakOff.isReceived()) {
        setFailed();
        return;
    }

    if (!mIsReady)
        return;

    if (!mIsSuccess) {
        if (mRemainingTries > 0) {
            --mRemainingTries;
            sendChatMessage();
            mIsReady = false;
        } else {
            setFailed();
        }
        return;
    }

    if (mReply.isReceived()) {
        setFinished();
        return;
    }

    ksys::Timer::update(&mTimeoutTimer, -1.0f);
    if (mTimeoutTimer <= 0.0f)
        setFailed();
}

// NON_MATCHING: the loop induction variable is strength-reduced to a running byte offset instead of
// being multiplied by the element stride.
ksys::act::BaseProcLink* EnemyFortressChatTalk::pickRandomChatPartner() {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
    auto* unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
    if (!unit)
        return &ksys::act::getDummyBaseProcLink();

    auto* chosen = static_cast<ksys::act::BaseProcLink*>(nullptr);
    u32 numCandidates = 1;
    for (s32 i = 0; i < 0x20; ++i) {
        auto* link = &unit->mRegistedActorSet.mLinks[i].link;
        if (*link == *mTargetActor_d)
            continue;
        if (!link->hasProcInCalcState())
            continue;

        // Reservoir sampling: pick this candidate with probability 1/numCandidates.
        if (sead::GlobalRandom::instance()->getU32(numCandidates) == 0)
            chosen = link;
        ++numCandidates;
    }

    if (chosen)
        return chosen;
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: the loop induction variable is strength-reduced to a running byte offset instead of
// being multiplied by the element stride.
ksys::act::BaseProcLink* EnemyFortressChatTalk::pickRandomChatPartnerWithEnemyFlag() {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
    auto* unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
    if (!unit)
        return &ksys::act::getDummyBaseProcLink();

    auto* chosen = static_cast<ksys::act::BaseProcLink*>(nullptr);
    u32 numCandidates = 1;
    for (s32 i = 0; i < 0x20; ++i) {
        auto* link = &unit->mRegistedActorSet.mLinks[i].link;
        if (*link == *mTargetActor_d)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (link->hasProcInCalcState() &&
            uking::act::Enemy::testEnemyFlagsMaybe(accessor, 0x1000)) {
            // Reservoir sampling: pick this candidate with probability 1/numCandidates.
            if (sead::GlobalRandom::instance()->getU32(numCandidates) == 0)
                chosen = link;
            ++numCandidates;
        }
    }

    if (chosen)
        return chosen;
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: the resetPayload calls are devirtualised to direct calls instead of going through
// the receivers' vtable, which also changes how some values are kept in registers across the calls.
bool EnemyFortressChatTalk::handleMessage_(const ksys::Message& message) {
    if (mBreakOff.isReceived())
        return false;

    if (!mReply.isReceived() && mReply.receive(message)) {
        if (mReply.mTargetLink.mLink == *mTargetActor_d)
            return true;

        mReply.reset();
        mReply.resetPayload();
        return false;
    }

    if (!mBreakOff.isReceived() && mBreakOff.receive(message)) {
        if (mBreakOff.mTargetLink.mLink == *mTargetActor_d) {
            mReply.reset();
            mReply.resetPayload();
            return true;
        }

        mBreakOff.reset();
        mBreakOff.resetPayload();
    }

    return false;
}

bool EnemyFortressChatTalk::handleAck_(const ksys::MessageAck& ack) {
    if (!isExpectedChatAck(ack))
        return false;

    mIsReady = true;
    mIsSuccess = ack.isSuccess() && ack.isDestinationValid();
    return true;
}

void EnemyFortressChatTalk::sendChatMessage() {}

bool EnemyFortressChatTalk::isExpectedChatAck(const ksys::MessageAck& ack) const {
    return false;
}

}  // namespace uking::action
