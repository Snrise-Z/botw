#include "Game/Actor/AI/aiCircleMoveInFluid.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

static f32 wrapCircleAngle(f32 angle) {
    const f32 turns = angle * (1.0f / sead::Mathf::pi2());
    angle -= sead::Mathf::floor(turns) * sead::Mathf::pi2();
    return angle >= sead::Mathf::pi2() ? 0.0f : angle;
}

// NON_MATCHING: The timer is zeroed after the circle fields instead of before them.
CircleMoveInFluid::CircleMoveInFluid(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CircleMoveInFluid::~CircleMoveInFluid() = default;

bool CircleMoveInFluid::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: The actor pointer reload is rescheduled around the deletion radius calculation.
void CircleMoveInFluid::enter_(ksys::act::ai::InlineParamPack* params) {
    mOffsetY = 0.0f;
    initCenterPos();
    changeToMove();

    if (*mIsSetSystemDeleteDistance_s) {
        f32 distance;
        if (auto* obj = mActor->getMapObject())
            distance = ksys::map::PlacementMgr::instance()->getDeleteDistance(obj);
        else
            distance = ksys::map::getActorTraverseDist(mActor->getName(), 1.0f) + 10.0f;
        const f32 radius = sead::Mathf::max(*mRadiusX_s, *mRadiusZ_s);
        mActor->setDeleteDistance(distance + radius * *mMaxRandRadiusRate_s);
    }
}

inline void CircleMoveInFluid::randomizeHeight() {
    const f32 range = *mRandRangeY_s;
    const f32 offset = (range + range) * sead::GlobalRandom::instance()->getF32() - range;
    mTargetOffsetY = *mRandRangeYOffest_s + offset;
    mChangeTimer.reset(*mChangeInterval_s +
                       *mRandChangeInterval_s * sead::GlobalRandom::instance()->getF32());
}

// NON_MATCHING: The final angle wrap selects zero with the inverted comparison and swapped
// operands.
void CircleMoveInFluid::changeToMove() {
    sead::Vector3f center;
    getCenterPos(&center);

    auto front = mActor->getMtx().getBase(2);
    front.y = 0.0f;
    front.normalize();

    const f32 min_rate = sead::Mathf::clampMax(*mMinRandRadiusRate_s, *mMaxRandRadiusRate_s);
    setCircleRadii(*mRadiusX_s, *mRadiusZ_s,
                   sead::GlobalRandom::instance()->getF32Range(min_rate, *mMaxRandRadiusRate_s));
    mReverse = sead::GlobalRandom::instance()->getF32() < *mReverseMoveRate_s;
    const f32 yaw = sead::Mathf::atan2(front.x, front.z);
    const f32 offset = sead::GlobalRandom::instance()->getF32Range(0.0f, sead::Mathf::pi() / 3.0f);
    mAngleX = wrapCircleAngle(yaw + (mReverse ? -1.0f : 1.0f) * offset);
    mAngleZ = mAngleX;
    randomizeHeight();

    updateCircleAnglesAndOffsetY();
    sead::Vector3f target;
    calcCirclePos(&target);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: The random generator and height range loads are swapped on timer expiry.
void CircleMoveInFluid::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeToMove();
    else
        child->isChangeable();

    if (!isCurrentChild("移動"))
        return;
    if (*mChangeInterval_s >= 0.0f) {
        mChangeTimer.update();
        if (mChangeTimer.value <= sead::Mathf::epsilon())
            randomizeHeight();
    }

    updateCircleAnglesAndOffsetY();
    sead::Vector3f target;
    calcCirclePos(&target);
    // changeChild re-enters an existing child; update the one captured at frame start.
    child->setDynamicParam(target, "TargetPos");
}

void CircleMoveInFluid::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CircleMoveInFluid::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRadiusX_s, "RadiusX");
    getStaticParam(&mRadiusZ_s, "RadiusZ");
    getStaticParam(&mMinRandRadiusRate_s, "MinRandRadiusRate");
    getStaticParam(&mMaxRandRadiusRate_s, "MaxRandRadiusRate");
    getStaticParam(&mAddAngleRateX_s, "AddAngleRateX");
    getStaticParam(&mAddAngleRateZ_s, "AddAngleRateZ");
    getStaticParam(&mRandRangeY_s, "RandRangeY");
    getStaticParam(&mRandRangeYOffest_s, "RandRangeYOffest");
    getStaticParam(&mLimitSpeedMoveY_s, "LimitSpeedMoveY");
    getStaticParam(&mChangeInterval_s, "ChangeInterval");
    getStaticParam(&mRandChangeInterval_s, "RandChangeInterval");
    getStaticParam(&mReverseMoveRate_s, "ReverseMoveRate");
    getStaticParam(&mIsSetSystemDeleteDistance_s, "IsSetSystemDeleteDistance");
}

void CircleMoveInFluid::initCenterPos() {
    mActor->getMtx().getTranslation(mCenterPos);
}

void CircleMoveInFluid::setCircleRadii(f32 radius_x, f32 radius_z, f32 rate) {
    mRadiusX = radius_x * rate;
    mRadiusZ = radius_z * rate;
}

void CircleMoveInFluid::getCenterPos(sead::Vector3f* out) const {
    out->set(mCenterPos);
}

void CircleMoveInFluid::calcCirclePos(sead::Vector3f* out) const {
    if (!out)
        return;
    getCenterPos(out);
    out->x += sead::Mathf::cos(mAngleX) * mRadiusX;
    out->y += mOffsetY;
    out->z += sead::Mathf::sin(mAngleZ) * mRadiusZ;
}

// NON_MATCHING: Angle wrapping uses inverted selects and the minimum Y step is selected
// branchlessly.
void CircleMoveInFluid::updateCircleAnglesAndOffsetY() {
    // The configured radii and random scale must leave both effective radii nonzero.
    const f32 step_x = *mSpeed_s / mRadiusX * *mAddAngleRateX_s;
    const f32 step_z = *mSpeed_s / mRadiusZ * *mAddAngleRateZ_s;
    mAngleX += (mReverse ? -step_x : step_x) * ksys::VFR::instance()->getDeltaFrame();
    mAngleZ += (mReverse ? -step_z : step_z) * ksys::VFR::instance()->getDeltaFrame();
    mAngleX = wrapCircleAngle(mAngleX);
    mAngleZ = wrapCircleAngle(mAngleZ);

    const f32 delta = mTargetOffsetY - mOffsetY;
    const f32 distance = delta > 0.0f ? delta : -delta;
    if (distance <= 0.01f) {
        mOffsetY = mTargetOffsetY;
    } else if (distance * 0.16f > *mLimitSpeedMoveY_s) {
        mOffsetY += delta < 0.0f ? -*mLimitSpeedMoveY_s : *mLimitSpeedMoveY_s;
    } else if (distance * 0.16f < 0.01f) {
        mOffsetY += delta < 0.0f ? -0.01f : 0.01f;
    } else {
        mOffsetY += delta * 0.16f;
    }
}

}  // namespace uking::ai
