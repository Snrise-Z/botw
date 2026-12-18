#include "Game/Actor/Action/actionPuddle.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::action {

Puddle::Puddle(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Puddle::~Puddle() = default;

bool Puddle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// The puddle is lowered into the ground by the amount of precipitation on the current stage.
void Puddle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    const f32 sink = 1.0f - ksys::world::Manager::instance()->getWeatherMgr()->mRainRatio;

    sead::Matrix34f mtx;
    actor->getHomeMtx(&mtx);
    mtx.m[1][3] -= sink;
    actor->setMtx(mtx, false, true);
}

void Puddle::leave_() {
    ksys::act::ai::Action::leave_();
}

void Puddle::loadParams_() {}

void Puddle::calc_() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    const f32 sink = 1.0f - ksys::world::Manager::instance()->getWeatherMgr()->mSnowIntensity;

    sead::Matrix34f mtx;
    mActor->getHomeMtx(&mtx);
    mtx.m[1][3] -= sink;
    body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

}  // namespace uking::action
