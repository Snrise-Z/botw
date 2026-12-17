#include "Game/Actor/Action/actionGraveAttack.h"

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

GraveAttack::GraveAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GraveAttack::~GraveAttack() = default;

bool GraveAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the original keeps the time parameter in a different register and schedules the
// reads of the time parameter and of the actor pointer around the scale stores differently.
void GraveAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getScale() = sead::Vector3f(1.0f, 1.0f / static_cast<f32>(*mTime_s), 1.0f);
    mTimer = static_cast<f32>(*mTime_s);

    auto* sensor = uking::act::getActorAttackSensor(mActor);
    sensor->setAttackParams(0.0f, 0x2000, 0x400c, *mAttackPower_m, 1000, 9999, 1, 5, false, 1, -1);

    uking::act::addAtkBodyToWorldByName(mActor, "AtkBody", nullptr);
    uking::act::enableAtkSensorBodyByName(mActor, "AtkBody", nullptr);

    mState = 0;
}

void GraveAttack::leave_() {
    uking::act::setAtkBodyNoHitByName(mActor, "AtkBody", nullptr);
    uking::act::removeAtkBodyFromWorldByName(mActor, "AtkBody");
}

void GraveAttack::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mKeepTime_s, "KeepTime");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

// NON_MATCHING: the original keeps the time parameter in a different register.
void GraveAttack::calc_() {
    switch (mState) {
    case 0: {
        ksys::Timer::update(&mTimer, -1.0f);
        const f32 time = static_cast<f32>(*mTime_s);
        mActor->getScale() = sead::Vector3f(1.0f, (time - mTimer) / time, 1.0f);
        if (mTimer <= 0.0f) {
            mActor->getScale() = sead::Vector3f::ones;
            mTimer = static_cast<f32>(*mKeepTime_s);
            mState = 1;
        }
        break;
    }
    case 1:
        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer <= 0.0f) {
            setFinished();
            mState = 2;
        }
        break;
    }
}

}  // namespace uking::action
