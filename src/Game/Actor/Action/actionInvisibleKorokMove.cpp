#include "Game/Actor/Action/actionInvisibleKorokMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

InvisibleKorokMove::InvisibleKorokMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

InvisibleKorokMove::~InvisibleKorokMove() = default;

bool InvisibleKorokMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void InvisibleKorokMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void InvisibleKorokMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void InvisibleKorokMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mIsBezier_d, "IsBezier");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: register allocation and stack frame differ. The original keeps the actor position
// and several temporaries in a larger stack frame, while our build keeps them in registers; the
// control flow, calls and result are identical.
void InvisibleKorokMove::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    if (*mIsBezier_d) {
        cc->setPosition(*mTargetPos_d);
        setFinished();
        return;
    }

    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f pos{mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]};
    const f32 speed = *mSpeed_d;
    const f32 step = speed * ksys::VFR::instance()->getDeltaFrame();

    const sead::Vector3f diff = *mTargetPos_d - pos;
    const f32 distance = diff.length();

    sead::Vector3f new_pos;
    if (distance <= step)
        new_pos = *mTargetPos_d;
    else
        new_pos = pos + diff * (step / distance);
    cc->setPosition(new_pos);

    const f32 dx = new_pos.x - mTargetPos_d->x;
    const f32 dz = new_pos.z - mTargetPos_d->z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) < speed)
        setFinished();
}

}  // namespace uking::action
