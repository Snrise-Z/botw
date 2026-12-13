#include "Game/Actor/AI/aiEnemyFortressChat.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiRegistedActorUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

MessageSenderFortressChatEnd::~MessageSenderFortressChatEnd() = default;

EnemyFortressChat::EnemyFortressChat(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mMessageSender(&mActor->getMessageTransceiver(), mActor) {}

EnemyFortressChat::~EnemyFortressChat() = default;

bool EnemyFortressChat::init_(sead::Heap* heap) {
    return true;
}

void EnemyFortressChat::enter_(ksys::act::ai::InlineParamPack* params) {
    mTargetLink.reset();
    changeToCallOut();
}

// NON_MATCHING: the loop induction variable is strength-reduced to a running byte offset instead of
// being multiplied by the element stride.
void EnemyFortressChat::leave_() {
    if (isActorDeletedOrDeleting())
        return;

    auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
    auto* unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
    if (!unit)
        return;

    for (s32 i = 0; i < 0x20; ++i)
        mMessageSender.sendMessageToProcLink(&unit->mRegistedActorSet.mLinks[i].link, true);
}

void EnemyFortressChat::loadParams_() {
    getStaticParam(&mNextPer_s, "NextPer");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

// NON_MATCHING: the loop induction variable is strength-reduced to a running byte offset instead of
// being multiplied by the element stride.
void EnemyFortressChat::changeToCallOut() {
    auto* unit = static_cast<uking::ai::RegistedActorUnit*>(nullptr);
    if (mRegistedActorUnit_a != nullptr) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
        unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
    }

    if (unit != nullptr) {
        auto* chosen = &ksys::act::getDummyBaseProcLink();
        u32 numCandidates = 0;
        for (s32 i = 0; i < 0x20; ++i) {
            auto* link = &unit->mRegistedActorSet.mLinks[i].link;
            if (!link->hasProcInCalcState())
                continue;
            if (*link == mTargetLink)
                continue;

            // Reservoir sampling: pick this candidate with probability 1/numCandidates.
            if (sead::GlobalRandom::instance()->getU32(numCandidates) == 0)
                chosen = link;
            ++numCandidates;
        }
        mTargetLink = *chosen;
    } else {
        mTargetLink.reset();
        setFailed();
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(mTargetLink, "TargetActor", -1);
    changeChild("呼びかけ", &pack);
}

void EnemyFortressChat::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("呼びかけ")) {
            if (child->isFailed())
                setFailed();
            else
                changeToTurnAround();
        } else if (isCurrentChild("向き直り")) {
            changeToTalk();
        } else if (*mNextPer_s < sead::GlobalRandom::instance()->getF32() * 100.0f) {
            changeToCallOut();
        } else {
            setFinished();
        }
    } else if (child->isChangeable() && !mTargetLink.hasProcInCalcState()) {
        setFailed();
    }
}

}  // namespace uking::ai
