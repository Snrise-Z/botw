#include "Game/Actor/Action/actionEnemyFortressSimpleAction.h"

#include "Game/Actor/AI/aiRegistedActorUnit.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

EnemyFortressSimpleAction::EnemyFortressSimpleAction(const InitArg& arg)
    : ForkTimer(arg), mFortressDanceSender(*mActor), mSeqNextSender(*mActor) {}

EnemyFortressSimpleAction::~EnemyFortressSimpleAction() = default;

MessageSenderFortressDance::~MessageSenderFortressDance() = default;

bool EnemyFortressSimpleAction::init_(sead::Heap* heap) {
    return ForkTimer::init_(heap);
}

void EnemyFortressSimpleAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkTimerBase::enter_(params);

    ksys::act::BaseProc* actor = mActor;
    mFortressDanceSender.mData.mLock.lock();
    mFortressDanceSender.mData.mProcLink.acquire(actor, false);
    mFortressDanceSender.mData.mValue = 0;
    mFortressDanceSender.mData.mLock.unlock();
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride. Codegen only.
void EnemyFortressSimpleAction::leave_() {
    if (!isActorDeletedOrDeleting()) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
        auto* unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
        if (unit != nullptr) {
            for (s32 i = 0; i < 0x20; ++i) {
                auto* link = &unit->mRegistedActorSet.mLinks[i].link;
                if (link->hasProcInCalcState())
                    mSeqNextSender.sendMessageToProcLink(link, true);
            }
        }
    }

    ForkTimerBase::leave_();
}

void EnemyFortressSimpleAction::loadParams_() {
    ForkTimer::loadParams_();
    getStaticParam(&mNoRequestTime_s, "NoRequestTime");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

// NON_MATCHING: the loop index is strength-reduced to a running byte offset instead of being
// multiplied by the element stride. Codegen only.
void EnemyFortressSimpleAction::calc_() {
    ForkTimerBase::calc_();

    auto* base = *static_cast<uking::AITreeVariableBase**>(mRegistedActorUnit_a);
    auto* unit = sead::DynamicCast<uking::ai::RegistedActorUnit>(base);
    if (unit == nullptr) {
        setFailed();
        return;
    }

    if (mTimer > static_cast<f32>(*mNoRequestTime_s)) {
        for (s32 i = 0; i < 0x20; ++i) {
            auto* link = &unit->mRegistedActorSet.mLinks[i].link;
            if (link->hasProcInCalcState())
                mFortressDanceSender.sendMessageToProcLink(link, true);
        }
    }
}

}  // namespace uking::action
