#include "Game/Actor/Action/actionSwimNoticeTurn.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SwimNoticeTurn::SwimNoticeTurn(const InitArg& arg) : WaterFloatBase(arg) {}

SwimNoticeTurn::~SwimNoticeTurn() = default;

void SwimNoticeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    auto* actor = mActor;
    if (actor != nullptr && actor->getASList() != nullptr) {
        uking::ai::ASHoldEvent event;
        if (uking::ai::checkASHoldEventStart(actor, 0x29, &event, 0, 0))
            setActorAngularVelocityToFacePoint(this, actor, event.mDuration);
    }

    mFlags.reset(Flag::Changeable);
}

void SwimNoticeTurn::leave_() {
    WaterFloatBase::leave_();
}

void SwimNoticeTurn::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mAngSpd_s, "AngSpd");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler orders the loads of the down direction, the damping ratio and the
// actor pointer slightly differently and negates the components of the direction vector in a
// different order; the stack layout and the computed values are identical.
void SwimNoticeTurn::calc_() {
    WaterFloatBase::calc_();

    auto* actor = mActor;
    if (actor != nullptr) {
        auto* as_list = actor->getASList();
        if (as_list != nullptr) {
            // dampHorizontalLinearVelocity damps the velocity except along this direction.
            sead::Vector3f down;
            uking::ai::ASHoldEvent event;
            if (uking::ai::checkASHoldEventStart(actor, 0x29, &event, 0, 0)) {
                setActorAngularVelocityToFacePoint(this, actor, event.mDuration);
            } else if (as_list->invokeSequenceCallback(0x29, nullptr, 0, 0,
                                                       &ksys::as::startASCallback8, 0, true)) {
                uking::act::reduceAngularVelocityByRatio(mActor, 0.99f);
            } else {
                uking::act::reduceAngularVelocityByRatio(actor, 0.4f);
            }

            down = -sead::Vector3f::ey;
            uking::act::dampHorizontalLinearVelocity(mActor, down, 0.1f);
        }
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
