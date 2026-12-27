#include "Game/Actor/Action/actionWaterExplode.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/seadVectorUtil.h"
#include "KingSystem/World/worldElementWater.h"

namespace uking::action {

WaterExplode::WaterExplode(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterExplode::~WaterExplode() = default;

bool WaterExplode::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto emit = [this](const sead::Vector3f& direction) {
        auto* actor = mActor;
        ksys::world::ElementWater::InitArg arg;
        arg.mActor = actor;
        actor->getMtx().getTranslation(arg.mPosition);
        arg.mDirection = direction;
        arg.mParams.mRadius = *mRadius_s;
        arg.mParams.mSpeed = *mSpeed_s * 30.0f;
        arg.mParams.mFlags |= 6;
        ksys::world::ElementWater::create(arg);
    };

    emit(sead::Vector3f::ey);

    // Three equally spaced jets at 45 degrees, with a random initial heading.
    const f32 component = sead::Mathf::rsqrt(2.0f);
    sead::Vector3f direction{0.0f, component, component};
    f32 angle = sead::GlobalRandom::instance()->getF32Range(0.0f, 360.0f);
    for (int i = 0; i < 3; ++i) {
        sead::rotateY(&direction, sead::Mathf::deg2rad(angle));
        emit(direction);
        angle = 120.0f;
    }
    setFinished();
}

void WaterExplode::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaterExplode::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
}

void WaterExplode::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
