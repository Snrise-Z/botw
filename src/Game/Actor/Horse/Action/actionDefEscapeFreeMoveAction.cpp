#include "Game/Actor/Horse/Action/actionDefEscapeFreeMoveAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

DefEscapeFreeMoveAction::DefEscapeFreeMoveAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DefEscapeFreeMoveAction::~DefEscapeFreeMoveAction() = default;

bool DefEscapeFreeMoveAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DefEscapeFreeMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DefEscapeFreeMoveAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void DefEscapeFreeMoveAction::loadParams_() {
    getStaticParam(&mRunAwaySpeed_s, "RunAwaySpeed");
    getStaticParam(&mRunAwayAngleSpeed_s, "RunAwayAngleSpeed");
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mRunAwayDistanceMin_s, "RunAwayDistanceMin");
    getStaticParam(&mRunAwayHeightOffset_s, "RunAwayHeightOffset");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mInWater_s, "InWater");
    getStaticParam(&mIsSnake_s, "IsSnake");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void DefEscapeFreeMoveAction::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: The converted radius-query result stays in a register instead of reusing the
// body position's stack slot. The final addition of the squared Z component swaps operands.
bool DefEscapeFreeMoveAction::hasGroundOrBlockingContact() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return false;
    if (cc->hasGroundHit())
        return true;

    auto* contacts = cc->getContactPointInfo();
    if (!contacts)
        return false;

    for (auto it = contacts->begin(), end = contacts->end(); it != end; ++it) {
        sead::Vector3f body_pos;
        cc->getCurrentRigidBodyPosition(&body_pos);
        auto diff =
            body_pos - it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

        // The distance limit is the success flag of the radius query, not the radius itself.
        f32 radius;
        const f32 limit = cc->getFormRadius(&radius, 0);
        if (diff.normalize() <= limit || diff.dot(cc->mVelocity) < 0.0f)
            return true;
    }
    return false;
}

}  // namespace uking::action
