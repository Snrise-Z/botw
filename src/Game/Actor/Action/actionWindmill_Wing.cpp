#include "Game/Actor/Action/actionWindmill_Wing.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

Windmill_Wing::Windmill_Wing(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Windmill_Wing::~Windmill_Wing() = default;

bool Windmill_Wing::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void Windmill_Wing::enter_(ksys::act::ai::InlineParamPack* params) {
    mSwayPhase = sead::GlobalRandom::instance()->getF32() * sead::Mathf::piHalf();
    updateRotateSpeed(true);
    startRotateAnim();
    if (*mIsTurnToWindDir_s)
        updateWingDirection(1.0f);
}

void Windmill_Wing::leave_() {
    ksys::act::ai::Action::leave_();
}

void Windmill_Wing::loadParams_() {
    getStaticParam(&mStartFrameRange_s, "StartFrameRange");
    getStaticParam(&mASPlaySpeedMin_s, "ASPlaySpeedMin");
    getStaticParam(&mASPlaySpeedMax_s, "ASPlaySpeedMax");
    getStaticParam(&mASPlaySpeedMinWindPower_s, "ASPlaySpeedMinWindPower");
    getStaticParam(&mASPlaySpeedMaxWindPower_s, "ASPlaySpeedMaxWindPower");
    getStaticParam(&mTurnRate_s, "TurnRate");
    getStaticParam(&mIsTurnToWindDir_s, "IsTurnToWindDir");
}

void Windmill_Wing::calc_() {
    updateRotateSpeed(false);
    if (*mIsTurnToWindDir_s)
        updateWingDirection(0.0f);
}

void Windmill_Wing::updateRotateSpeed(bool immediate) {
    auto* world = ksys::world::Manager::instance();
    if (!world)
        return;

    const f32 target = calcRotateSpeedFromWindSpeed(world->getWindSpeed());
    if (immediate)
        mRotateSpeed = target;
    else
        ksys::VFR::lerp(&mRotateSpeed, target, 0.005f);

    if (auto* list = mActor->getASList())
        list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setRate, mRotateSpeed);
    mActor->setXLinkPropertyValue(3, mRotateSpeed, false);
}

f32 Windmill_Wing::calcRotateSpeedFromWindSpeed(f32 wind_speed) {
    const f32 min_wind = sead::Mathf::min(*mASPlaySpeedMaxWindPower_s, *mASPlaySpeedMinWindPower_s);
    const f32 max_wind = sead::Mathf::max(*mASPlaySpeedMinWindPower_s, *mASPlaySpeedMaxWindPower_s);
    const f32 min_speed = sead::Mathf::min(*mASPlaySpeedMax_s, *mASPlaySpeedMin_s);
    const f32 max_speed = sead::Mathf::max(*mASPlaySpeedMin_s, *mASPlaySpeedMax_s);

    // The game samples the wind again rather than using the caller's reading.
    auto* world = ksys::world::Manager::instance();
    if (!world)
        return min_speed;

    wind_speed = world->getWindSpeed();
    if (wind_speed <= min_wind)
        return min_speed;
    if (wind_speed >= max_wind)
        return max_speed;

    const f32 wind_range = max_wind - min_wind;
    const f32 speed_range = max_speed - min_speed;
    return min_speed + (speed_range / wind_range) * (wind_speed - min_wind);
}

void Windmill_Wing::startRotateAnim() {
    playAS("Rotate", false, 0, 0, -1.0f);
}

// NON_MATCHING: the compiler allocates different registers for the X and Y wind components
// and the squared turn rate, and reverses the operands of the Y component's final lerp addition.
void Windmill_Wing::updateWingDirection(f32 turn_rate) {
    const sead::Vector3f up = sead::Vector3f::ey;
    sead::Vector3f wind_dir = sead::Vector3f::ez;
    f32 wind_speed = 1.0f;
    if (auto* world = ksys::world::Manager::instance()) {
        wind_dir = -world->getWindDirection();
        wind_speed = sead::Mathf::clamp(world->getWindSpeed(), 0.1f, 10.0f);
    }
    wind_dir.normalize();

    sead::Vector3f forward = sead::Vector3f::ez;
    sead::Matrix34f mtx = mActor->getMtx();
    auto* body = mActor->getMainBody();
    if (body)
        body->getTransform(&mtx);
    mtx.getBase(forward, 2);

    if (turn_rate > 0.0f) {
        ksys::VFR::lerp(&forward, wind_dir, turn_rate);
    } else {
        const f32 rate = (wind_speed / 10.0f) * *mTurnRate_s;
        ksys::VFR::lerp(&forward, wind_dir, rate * rate);
    }

    ksys::Timer::update(&mSwayPhase, wind_speed * 0.01f);
    if (mSwayPhase >= sead::Mathf::pi2())
        ksys::Timer::update(&mSwayPhase, -sead::Mathf::pi2());

    sead::Quatf sway;
    sway.setAxisRadian(sead::Vector3f::ey, sead::Mathf::sin(mSwayPhase) * 0.001f);
    sead::Matrix33f rotation;
    rotation.fromQuat(sway);
    forward.rotate(rotation);

    sead::Matrix34f target;
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::util::makeDirMtx(target, forward, up, pos, false);
    if (body)
        body->changeRotation(target);
}

}  // namespace uking::action
