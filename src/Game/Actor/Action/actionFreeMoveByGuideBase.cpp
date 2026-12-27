#include "Game/Actor/Action/actionFreeMoveByGuideBase.h"

#include <math/seadQuat.h>
#include "Game/Actor/actRemains.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

FreeMoveByGuideBase::FreeMoveByGuideBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FreeMoveByGuideBase::~FreeMoveByGuideBase() = default;

bool FreeMoveByGuideBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FreeMoveByGuideBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void FreeMoveByGuideBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void FreeMoveByGuideBase::loadParams_() {
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mMaxAngleAcc_s, "MaxAngleAcc");
    getStaticParam(&mAngleAccRatio_s, "AngleAccRatio");
    getStaticParam(&mKeepPlacementRotation_s, "KeepPlacementRotation");
    getStaticParam(&mIsTraceRailPointRotation_s, "IsTraceRailPointRotation");
    getStaticParam(&mKeepRotationBaseBoneName_s, "KeepRotationBaseBoneName");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFrontDir_d, "TargetFrontDir");
}

void FreeMoveByGuideBase::calc_() {
    ksys::act::ai::Action::calc_();
}

bool FreeMoveByGuideBase::traceRailPointRotation() {
    auto* body = mActor->getMainBody();
    if (!body || !*mIsTraceRailPointRotation_s || mActor->getProfile() != "Remains")
        return false;

    const auto* remains = sead::DynamicCast<act::Remains>(mActor);
    if (!remains || !remains->mRailMover)
        return false;
    const auto* rail = remains->mRailMover->getRail();
    if (!rail)
        return false;

    f32 progress = remains->mRailMover->getProgress();
    const s32 point = s32(progress);
    s32 next = s32(progress + 1.0f);
    if (next >= rail->getNumPoints()) {
        if (rail->isClosed()) {
            next = 0;
        } else {
            next = point;
            progress = point;
        }
    }

    const auto rotation = rail->getPoint(point)->getRotate();
    const auto next_rotation = rail->getPoint(next)->getRotate();
    sead::Matrix34f from, to, interpolated;
    from.makeR(rotation);
    to.makeR(next_rotation);
    interpolated.slerpTo(from, to, progress - s32(progress));

    // Preserve the rail's roll while aligning its forward axis with the guide direction.
    sead::Quatf alignment, orientation;
    alignment.makeVectorRotation(interpolated.getBase(2), *mTargetFrontDir_d);
    interpolated.toQuat(orientation);
    orientation.setMul(alignment, orientation);

    sead::Matrix34f target, transform;
    target.fromQuat(orientation);
    transform.slerpTo(remains->getMtx(), target, *mAngleAccRatio_s);
    transform.setTranslation(*mTargetPos_d);
    body->changePositionAndRotation(transform);
    return true;
}

}  // namespace uking::action
