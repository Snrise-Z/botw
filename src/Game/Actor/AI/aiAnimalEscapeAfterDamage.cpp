#include "Game/Actor/AI/aiAnimalEscapeAfterDamage.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiAnimalEscapeAI.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

AnimalEscapeAfterDamage::AnimalEscapeAfterDamage(const InitArg& arg) : AnimalEscapeAI(arg) {}

AnimalEscapeAfterDamage::~AnimalEscapeAfterDamage() = default;

bool AnimalEscapeAfterDamage::init_(sead::Heap* heap) {
    return AnimalEscapeAI::init_(heap);
}

void AnimalEscapeAfterDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalEscapeAI::enter_(params);
}

void AnimalEscapeAfterDamage::calc_() {
    AnimalEscapeAI::calc_();
}

void AnimalEscapeAfterDamage::leave_() {
    AnimalEscapeAI::leave_();
}

void AnimalEscapeAfterDamage::loadParams_() {
    AnimalEscapeAI::loadParams_();
}

void AnimalEscapeAfterDamage::changeToEscapeStartChild() {
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle))
        return changeChildWithTargetPosAhead();
    return AnimalEscapeAI::changeToEscapeStartChild();
}

// NON_MATCHING: pure codegen difference. The compiler lays the parameter pack and the target
// position out at different stack offsets and reorders the rigid body position query relative to
// the parameter pack construction; the computed target position and the call are identical.
void AnimalEscapeAfterDamage::changeChildWithTargetPosAhead() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f dir(cc->mVelocity.x, 0.0f, cc->mVelocity.z);
    const f32 speed = dir.length();
    if (speed > 0.0f)
        dir *= 5.0f / speed;

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f target_pos;
    cc->getCurrentRigidBodyPosition(&target_pos);
    target_pos += dir;

    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("ダメージ後", &params);
}

bool AnimalEscapeAfterDamage::isInEscapeStartChild() {
    if (AnimalEscapeAI::isInEscapeStartChild())
        return true;
    return isCurrentChild("ダメージ後");
}

}  // namespace uking::ai
