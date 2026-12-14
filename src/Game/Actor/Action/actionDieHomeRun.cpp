#include "Game/Actor/Action/actionDieHomeRun.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

DieHomeRun::DieHomeRun(const InitArg& arg) : Die(arg) {}

DieHomeRun::~DieHomeRun() = default;

bool DieHomeRun::init_(sead::Heap* heap) {
    return Die::init_(heap);
}

void DieHomeRun::enter_(ksys::act::ai::InlineParamPack* params) {
    Die::enter_(params);

    auto* actor = getActor();
    actor->getMtx().getTranslation(mStartPos);
    mTimer = 5.0f;
}

void DieHomeRun::leave_() {
    Die::leave_();
}

void DieHomeRun::loadParams_() {
    Die::loadParams_();
    getStaticParam(&mToStarHeight_s, "ToStarHeight");
    getStaticParam(&mFallHeight_s, "FallHeight");
}

void DieHomeRun::calc_() {
    Die::calc_();

    auto* actor = getActor();
    const f32 dy = actor->getMtx().getTranslation().y - mStartPos.y;
    if (dy < *mFallHeight_s || *mToStarHeight_s < dy) {
        mState = 2;
        setFinished();
        return;
    }

    ksys::Timer::update(&mTimer, -1.0f);
    if (!(mTimer < 0.0f))
        return;

    if (act::hasSteepContact(actor, false) || act::isBgGroundHit(actor, false)) {
        mState = 2;
        setFinished();
    }
}

}  // namespace uking::action
