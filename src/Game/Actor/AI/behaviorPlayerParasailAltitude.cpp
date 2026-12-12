#include "Game/Actor/AI/behaviorPlayerParasailAltitude.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::behavior {

namespace {
// XLink property that holds the actor's current height above the ground.
constexpr u32 cXLinkPropertyAltitude = 0x1f;

// The actor keeps its effects manager in a field that has no accessor yet, so read it directly
// until the actor header exposes one.
ksys::xlink::ActorEffects* getActorEffects(ksys::act::Actor* actor) {
    return *reinterpret_cast<ksys::xlink::ActorEffects**>(reinterpret_cast<u8*>(actor) + 0x568);
}
}  // namespace

PlayerParasailAltitude::PlayerParasailAltitude(const InitArg& arg) : Behavior(arg) {
    mElapsedFrames = 1;
    mUpdateAltitude = true;
}

PlayerParasailAltitude::~PlayerParasailAltitude() = default;

bool PlayerParasailAltitude::init_(sead::Heap* heap) {
    return true;
}

void PlayerParasailAltitude::enter() {
    mAltitude = 0.0f;
    getActorEffects(mActor)->mSLinkUserInstance->setPropertyValue(cXLinkPropertyAltitude, 0.0f);
    getActorEffects(mActor)->mELinkUserInstance->setPropertyValue(cXLinkPropertyAltitude,
                                                                  mAltitude);

    mRayCast = ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::HitAll);
    if (mRayCast != nullptr) {
        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityGround);
        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityWater);
    }

    if (mRayCast != nullptr) {
        mActor->getMtx().getTranslation(mRayStart);
        mRayCast->setStartAndDisplacement(mRayStart, sead::Vector3f{0.0f, -50.0f, 0.0f});
        mRayCast->submitRequest(ksys::phys::ContactLayerType::Entity);
    }

    mUpdateAltitude = true;
}

void PlayerParasailAltitude::calc() {
    if (mRayCast == nullptr) {
        mRayCast =
            ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::HitAll);
        if (mRayCast == nullptr) {
            ++mElapsedFrames;
            return;
        }

        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityGround);
        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        mRayCast->enableLayer(ksys::phys::ContactLayer::EntityWater);
    }

    if (mRayCast == nullptr || !mRayCast->isCasted()) {
        ++mElapsedFrames;
        return;
    }

    f32 altitude;
    if (mRayCast->hasHit()) {
        sead::Vector3f hit_pos;
        mRayCast->getHitPosition(&hit_pos);
        altitude = (mRayStart - hit_pos).length();
    } else {
        altitude = 50.0f;
    }

    if (mUpdateAltitude) {
        mAltitude = altitude;
        mUpdateAltitude = false;
    } else {
        const f32 diff = altitude - mAltitude;
        const f32 step = static_cast<f32>(mElapsedFrames);
        if (sead::Mathf::abs(diff) < step)
            mAltitude = altitude;
        else
            mAltitude += diff > 0.0f ? step : -step;
    }

    mRayCast->resetCastResult();
    mElapsedFrames = 1;

    getActorEffects(mActor)->mSLinkUserInstance->setPropertyValue(cXLinkPropertyAltitude,
                                                                  mAltitude);
    getActorEffects(mActor)->mELinkUserInstance->setPropertyValue(cXLinkPropertyAltitude,
                                                                  mAltitude);

    mActor->getMtx().getTranslation(mRayStart);
    mRayCast->setStartAndDisplacement(mRayStart, sead::Vector3f{0.0f, -50.0f, 0.0f});
    mRayCast->submitRequest(ksys::phys::ContactLayerType::Entity);
}

void PlayerParasailAltitude::leave() {
    mRayCast->release();

    mAltitude = 0.0f;
    getActorEffects(mActor)->mSLinkUserInstance->setPropertyValue(cXLinkPropertyAltitude, 0.0f);
    getActorEffects(mActor)->mELinkUserInstance->setPropertyValue(cXLinkPropertyAltitude,
                                                                  mAltitude);
}

void PlayerParasailAltitude::loadParams() {}

}  // namespace uking::behavior
