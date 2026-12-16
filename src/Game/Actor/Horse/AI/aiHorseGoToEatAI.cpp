#include "Game/Actor/Horse/AI/aiHorseGoToEatAI.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

HorseGoToEatAI::HorseGoToEatAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseGoToEatAI::~HorseGoToEatAI() = default;

bool HorseGoToEatAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseGoToEatAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    pack.addFloat(0.0f, "DistanceKept", -1);
    changeChild("移動", &pack);

    mTimer = 0.0f;

    ksys::act::ActorLinkConstDataAccess accessor;
    u32 target_id = -1;
    if (ksys::act::acquireActor(mTargetActor_d, &accessor))
        target_id = accessor.getId();

    mTargetActorId = target_id;
}

void HorseGoToEatAI::calc_() {
    if (isCurrentChild("移動")) {
        if (*mTimeoutFrame_s >= 1) {
            ksys::Timer::update(&mTimer, 1.0f);
            if (mTimer > static_cast<f32>(*mTimeoutFrame_s)) {
                setFailed();
                return;
            }
        }

        if (!mTargetActor_d->hasProc()) {
            setFailed();
            return;
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        const bool is_move = isCurrentChild("移動");
        const bool finished = child->isFinished();

        if (is_move) {
            if (finished) {
                ksys::act::ai::InlineParamPack pack;
                pack.addActor(*mTargetActor_d, "TargetActor", -1);
                changeChild("食べる", &pack);
            } else {
                setFailed();
            }
        } else if (finished) {
            setFinished();
        } else {
            setFailed();
        }
        return;
    }

    child->isChangeable();
}

void HorseGoToEatAI::leave_() {
    if (auto* horse = sead::DynamicCast<uking::act::HorseBase>(mActor))
        horse->releaseEatTarget(mTargetActorId);

    if (auto* rideable = mActor->getRideable())
        rideable->mASController.clearRequestedAS(false);
}

void HorseGoToEatAI::loadParams_() {
    getStaticParam(&mTimeoutFrame_s, "TimeoutFrame");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
