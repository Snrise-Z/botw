#include "Game/Actor/Action/actionTornadoMove.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

TornadoMove::TornadoMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TornadoMove::~TornadoMove() = default;

bool TornadoMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TornadoMove::enter_(ksys::act::ai::InlineParamPack*) {
    mDeleteTimer.reset(*mDeleteTimer_s);
    mIgnoreHitTimer.reset(*mIgnoreHitFrame_s);
    mElapsedTimer.reset(0.0f, 1.0f);
    mAmplitude = *mMinAmplitude_s;
    const auto start = mActor->getMtx();
    mStartPos = start.getTranslation();
    mStartRotation = start;
    if (auto* body = mActor->getMainBody())
        body->setGravityFactor(0.0f);
}

void TornadoMove::leave_() {
    if (mBgSensor && mBgSensor->isAddedToWorld()) {
        mBgSensor->removeFromWorld();
        mBgSensor = nullptr;
    }
}

void TornadoMove::loadParams_() {
    getStaticParam(&mMaxAmplitude_s, "MaxAmplitude");
    getStaticParam(&mMinAmplitude_s, "MinAmplitude");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mAmplitudeAddRate_s, "AmplitudeAddRate");
    getStaticParam(&mDeleteTimer_s, "DeleteTimer");
    getStaticParam(&mFrequency_s, "Frequency");
    getStaticParam(&mIgnoreHitFrame_s, "IgnoreHitFrame");
}

void TornadoMove::calc_() {
    const auto& max_amplitude = *mMaxAmplitude_s;
    const f32 rate = *mAmplitudeAddRate_s * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mAmplitude, max_amplitude, rate);

    const auto pos = mActor->getMtx().getTranslation();
    const auto rotation = mStartRotation;
    const sead::Vector3f velocity{0.0f, 0.0f, *mMaxSpeed_s};
    const auto forward = rotation * (velocity * mElapsedTimer.value);
    auto lateral = forward.cross(sead::Vector3f::ey);
    lateral.normalize();
    lateral *= sead::Mathf::sin(mElapsedTimer.value * *mFrequency_s) * mAmplitude;
    mElapsedTimer.update();

    // Limit the step in three dimensions, then keep the launch height.
    auto step = mStartPos + forward + lateral - pos;
    const f32 distance = step.normalize();
    step *= sead::Mathf::min(distance, *mMaxSpeed_s + mAmplitude * 0.05f);
    auto next_pos = pos + step;
    next_pos.y = mStartPos.y;
    const sead::Matrix34f transform(mStartRotation, next_pos);
    if (auto* body = mActor->getMainBody())
        body->changePositionAndRotation(transform);
    if (mBgSensor && mBgSensor->isAddedToWorld())
        mBgSensor->setTransform(transform);

    mIgnoreHitTimer.update();
    if (mIgnoreHitTimer.value <= sead::Mathf::epsilon() && !mBgSensor) {
        mBgSensor = mActor->findPhysicsBodyByName(act::getStr_EntitySensor().cstr(), "BgSensor");
        if (mBgSensor && !mBgSensor->isAddedToWorld()) {
            mBgSensor->setTransform(transform);
            mBgSensor->addToWorld();
            mBgSensor->setNoCollisionResponse();
            mBgSensor->setGravityFactor(0.0f);
        }
    }

    const auto hit_background = [this] {
        if (!(mIgnoreHitTimer.value <= sead::Mathf::epsilon()) || !mBgSensor)
            return false;
        auto* info = mBgSensor->getCollisionInfo();
        return info && !info->getCollidingBodies().isEmpty();
    };
    if (hit_background() || act::hasAttackInfo(mActor)) {
        setFinished();
        return;
    }
    mDeleteTimer.update();
    if (mDeleteTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

}  // namespace uking::action
