#include "Game/Actor/Action/actionPriestBossShadowCloneVanish.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

PriestBossShadowCloneVanish::PriestBossShadowCloneVanish(const InitArg& arg)
    : PriestBossCloneFastWarp(arg) {}

PriestBossShadowCloneVanish::~PriestBossShadowCloneVanish() = default;

bool PriestBossShadowCloneVanish::init_(sead::Heap* heap) {
    return PriestBossCloneFastWarp::init_(heap);
}

void PriestBossShadowCloneVanish::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossCloneFastWarp::enter_(params);

    mTimer.value = mTimer.previous_value = *mDelayFrames_s;
}

void PriestBossShadowCloneVanish::leave_() {
    PriestBossCloneFastWarp::leave_();
}

void PriestBossShadowCloneVanish::loadParams_() {
    PriestBossCloneFastWarp::loadParams_();
    getStaticParam(&mDelayFrames_s, "DelayFrames");
}

void PriestBossShadowCloneVanish::calc_() {
    PriestBossCloneFastWarp::calc_();

    if (isFinished() || isFailed())
        return;

    mTimer.update();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        uking::act::vanishEnemy(mActor);
        setFinished();
    }
}

}  // namespace uking::action
