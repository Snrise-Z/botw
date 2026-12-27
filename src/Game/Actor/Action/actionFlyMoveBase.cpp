#include "Game/Actor/Action/actionFlyMoveBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

// NON_MATCHING: codegen only. The address of the class vtable is computed two instructions later
// than in the original (after the first member initialisation store), so the stores around it are
// scheduled one slot apart. The same stores happen in the same order and the resulting object is
// identical.
FlyMoveBase::FlyMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool FlyMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FlyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void FlyMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void FlyMoveBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mHorizontalFinRadius_s, "HorizontalFinRadius");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mVerticalFinLength_s, "VerticalFinLength");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void FlyMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: The vertical component is loaded together with a horizontal component of the
// target.
bool FlyMoveBase::isWithinTargetRange() {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f target;
    getTargetPosWithHeightOffset(&target);
    const auto diff = target - pos;
    if (sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z) <= *mHorizontalFinRadius_s)
        return sead::Mathf::abs(diff.y) <= *mVerticalFinLength_s;
    return false;
}

void FlyMoveBase::getDirAndDistToTarget(sead::Vector3f* dir, f32* dist) {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f target;
    getTargetPosWithHeightOffset(&target);
    target -= pos;
    const f32 distance = target.normalize();
    if (dir)
        dir->e = target.e;
    if (dist)
        *dist = distance;
}

// NON_MATCHING: The two blocking paths share the timer update and threshold test.
bool FlyMoveBase::isStuckAgainstObstacle(const sead::Vector3f& dir) {
    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (act::hasSteepContact(actor, false) &&
        dir.dot(act::getSteepContact(actor, 0)->separatingNormal) < 0.0f) {
        mBlockedTimer.update();
        return mBlockedTimer.value > 20.0f;
    }

    if (cc && cc->wasContactProcessed()) {
        if (auto* contacts = cc->getContactPointInfo()) {
            const auto pos = actor->getMtx().getTranslation();
            for (auto it = contacts->begin(), end = contacts->end(); it != end; ++it) {
                sead::Vector3f contact;
                it.getPointPosition(&contact, ksys::phys::ContactPointInfo::Iterator::Point::BodyA);
                auto to_contact = contact - pos;
                to_contact.normalize();
                constexpr f32 cos_limit = 0.49999997f;  // 60 degrees
                if (to_contact.dot(dir) >= cos_limit) {
                    mBlockedTimer.update();
                    return mBlockedTimer.value > 20.0f;
                }
            }
        }
    }
    mBlockedTimer.reset(0.0f, 1.0f);
    return false;
}

void FlyMoveBase::getTargetPosWithHeightOffset(sead::Vector3f* out) {
    if (out) {
        out->e = mTargetPos_d->e;
        out->y += *mTargetHeightOffset_s;
    }
}

}  // namespace uking::action
