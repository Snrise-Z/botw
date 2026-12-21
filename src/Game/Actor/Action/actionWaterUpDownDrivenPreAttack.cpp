#include "Game/Actor/Action/actionWaterUpDownDrivenPreAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

WaterUpDownDrivenPreAttack::WaterUpDownDrivenPreAttack(const InitArg& arg)
    : WaterUpDownAnmDrivenMove(arg) {}

WaterUpDownDrivenPreAttack::~WaterUpDownDrivenPreAttack() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the destructor from being folded into the base destructor, which would drop the store
    // of this class's vtable pointer.
    asm("");
#endif
}

bool WaterUpDownDrivenPreAttack::init_(sead::Heap* heap) {
    return WaterUpDownAnmDrivenMove::init_(heap);
}

void WaterUpDownDrivenPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterUpDownAnmDrivenMove::enter_(params);
}

void WaterUpDownDrivenPreAttack::leave_() {
    WaterUpDownAnmDrivenMove::leave_();
}

void WaterUpDownDrivenPreAttack::loadParams_() {
    WaterUpDownAnmDrivenMove::loadParams_();
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the direction and gravity components are kept in different registers and the
// gravity vector is spilled to and reloaded from the stack instead of staying in callee-saved
// registers; every value and branch is identical.
void WaterUpDownDrivenPreAttack::updateRotation(ksys::phys::CharacterController* cc) {
    if (!uking::ai::checkASHoldEventActive(mActor, 0x29, nullptr, false, false)) {
        uking::act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
        return;
    }

    sead::Vector3f up;
    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();

    uking::act::getActorGravity(&up, mActor);
    const f32 gravity_length = up.length();
    up = -up;
    if (gravity_length > 0.0f)
        up *= 1.0f / gravity_length;
    if (gravity_length < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    uking::act::rotateMtx33TowardsDirAtSpeed(&mRotationMtx, dir, up, true, *mTurnSpeed_s);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

void WaterUpDownDrivenPreAttack::calc_() {
    WaterUpDownAnmDrivenMove::calc_();
}

}  // namespace uking::action
