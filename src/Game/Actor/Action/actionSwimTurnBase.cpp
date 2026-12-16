#include "Game/Actor/Action/actionSwimTurnBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SwimTurnBase::SwimTurnBase(const InitArg& arg) : SwimRotateBase(arg) {}

// The explicit member destructor call keeps the generated destructor identical to the original;
// VFRValue's destructor is trivial, so this is equivalent to the implicit call.
SwimTurnBase::~SwimTurnBase() {
    mRotSpeedVFR.~VFRValue();
}

bool SwimTurnBase::init_(sead::Heap* heap) {
    return SwimRotateBase::init_(heap);
}

void SwimTurnBase::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimRotateBase::enter_(params);
}

void SwimTurnBase::leave_() {
    SwimRotateBase::leave_();
}

void SwimTurnBase::loadParams_() {
    SwimRotateBase::loadParams_();
    getStaticParam(&mFinRotate_s, "FinRotate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void SwimTurnBase::getTurnTargetPos(sead::Vector3f* pos) {
    if (pos == nullptr)
        return;

    pos->set(*mTargetPos_d);
}

// NON_MATCHING: the compiler emits the negation of the scaled gravity vector eagerly and keeps the
// intermediate vectors in the stack slot on every path instead of in registers, and copies the
// fallback up direction and the actor's forward axis with merged stores; the up direction, the
// direction to the target and the finish test are identical.
void SwimTurnBase::calc_() {
    SwimRotateBase::calc_();

    auto* actor = mActor;

    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, actor);
    up_dir *= 0.0011111111f;
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    sead::Vector3f target_pos;
    getTurnTargetPos(&target_pos);
    sead::Vector3f dir = target_pos - actor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.normalize();

    sead::Vector3f front_dir = actor->getMtx().getBase(2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up_dir);
    front_dir.normalize();

    if (front_dir.dot(dir) >= sead::Mathf::cos(*mFinRotate_s))
        setFinished();
}

}  // namespace uking::action
