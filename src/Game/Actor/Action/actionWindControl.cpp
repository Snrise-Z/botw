#include "Game/Actor/Action/actionWindControl.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

WindControl::WindControl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool WindControl::init_(sead::Heap* heap) {
    mWindCapsule.init(heap);

    // Wind generators that are attached to a "WindGeneratorLength" actor use the ascending link.
    if (mActor && mActor->getName() == "WindGeneratorLength")
        mWindCapsule.setIsAscending(true);

    return true;
}

void WindControl::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mRadSpeed = actor->hasPlacementLinkForBasicSig() ? 0.0f : *mMaxRadSpeed_s;

    if (!mTargetNodeName_s.isEmpty() && !mBoneHandle.isBound()) {
        mBoneHandle.setName(mTargetNodeName_s);
        actor->boneHandleStuff(&mBoneHandle, false);
    }

    mProbedDistance = 0.1f;
    mWindLength = 1.0f;
}

void WindControl::leave_() {
    if (mBoneHandle.isBound())
        mActor->unbindBoneHandle(&mBoneHandle);

    mWindCapsule.deinit(false);
}

bool WindControl::hasUpdateForPreDeleteCb() {
    return true;
}

bool WindControl::updateForPreDelete() {
    return mWindCapsule.updateForPreDelete();
}

void WindControl::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxRadSpeed_s, "MaxRadSpeed");
    getStaticParam(&mRadAccel_s, "RadAccel");
    getStaticParam(&mTemperature_s, "Temperature");
    getStaticParam(&mUseEnvTemperature_s, "UseEnvTemperature");
    getStaticParam(&mIsModelControlOnly_s, "IsModelControlOnly");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

// NON_MATCHING: same control flow and values; the compiler keeps the address of the actor member in
// a register instead of reloading it from the object, retains the rotation sine in a register
// rather than on the stack while assembling the matrix, materialises the matrix's third row with
// immediates instead of loading the constant from .rodata, and picks the commutative operand order
// differently.
void WindControl::calc_() {
    if (!*mIsModelControlOnly_s) {
        const f32 radius = *mRadius_s;
        const f32 wind_speed = *mMaxSpeed_s * 30.0f * (mRadSpeed / *mMaxRadSpeed_s);

        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        const sead::Vector3f up = mActor->getMtx().getBase(2);

        {
            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            query.setGroundHit(ksys::phys::GroundHit::HitAll);
            query.enableLayer(ksys::phys::ContactLayer::EntityGround);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
            query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);

            // Probe upwards from the actor in steps, looking for a surface that limits the wind.
            const sead::Vector3f start = pos + up * mProbedDistance;
            mProbedDistance += 9.0f;
            const sead::Vector3f end = pos + up * (mProbedDistance + 1.0f);
            query.setStart(start);
            query.setEnd(end);

            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
                sead::Vector3f hit_pos;
                query.getHitPosition(&hit_pos);
                mWindLength = (hit_pos - pos).length();
                mProbedDistance = 0.1f;
            } else if (mWindLength < mProbedDistance) {
                mWindLength = mProbedDistance;
            }

            mWindLength = limitWindLength(mWindLength);
        }

        if (wind_speed > 0.0f)
            mWindCapsule.update(mActor->getMtx(), mWindLength, radius, wind_speed);
        else
            mWindCapsule.deinit(false);

        if (mProbedDistance > 200.0f)
            mProbedDistance = 0.1f;
    }

    f32 target;
    if (!mActor->hasPlacementLinkForBasicSig() || mActor->checkBasicSig())
        target = *mMaxRadSpeed_s;
    else
        target = 0.0f;

    const f32 step = *mRadAccel_s * ksys::VFR::instance()->getDeltaFrame();
    const bool reached_target = sead::Mathf::chase(&mRadSpeed, target, step);

    if (mBoneHandle.isBound())
        mBoneHandle.getMtx().makeR(sead::Vector3f(0.0f, 0.0f, mRadSpeed));

    if (mActor->hasPlacementLinkForBasicSig() && !mActor->checkBasicSig() && reached_target)
        setFinished();
}

f32 WindControl::limitWindLength(f32 length) const {
    return length;
}

}  // namespace uking::action
