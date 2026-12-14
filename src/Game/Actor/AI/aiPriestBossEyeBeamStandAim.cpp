#include "Game/Actor/AI/aiPriestBossEyeBeamStandAim.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PriestBossEyeBeamStandAim::PriestBossEyeBeamStandAim(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestBossEyeBeamStandAim::~PriestBossEyeBeamStandAim() = default;

bool PriestBossEyeBeamStandAim::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBossEyeBeamStandAim::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* cc = getActor()->getCharacterController()) {
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }
}

void PriestBossEyeBeamStandAim::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();

    const sead::Vector3f target = *mTargetPos_d;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const f32 dx = actor_pos.x - target.x;
    const f32 dz = actor_pos.z - target.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    const f32 target_y = target.y;

    if (!child) {
        if (dist < *mBorderDist_s && target_y < *mBorderHeight_s) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("近距離", &params);
        } else {
            changeToLongRangeChild();
        }
        return;
    }

    if (isCurrentChild("近距離")) {
        auto* current = getCurrentChild();
        if (current->isFinished() || current->isFailed()) {
            if (auto* cc = getActor()->getCharacterController()) {
                cc->setVelocity(sead::Vector3f::zero);
                cc->setAngularVelocity(sead::Vector3f::zero);
            }
            setFinished();
        }
        return;
    }

    child->setDynamicParam(*mAimTargetPos_d, "AimTargetPos");
    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (dist < *mBorderDist_s && target_y < *mBorderHeight_s) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("近距離", &params);
        return;
    }

    auto* current_child = getCurrentChild();
    if (current_child->isFinished() || current_child->isFailed())
        setFinished();
}

void PriestBossEyeBeamStandAim::changeToLongRangeChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mAimTargetPos_d, "AimTargetPos", -1);
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("遠距離", &params);
}

void PriestBossEyeBeamStandAim::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestBossEyeBeamStandAim::loadParams_() {
    getStaticParam(&mBorderDist_s, "BorderDist");
    getStaticParam(&mBorderHeight_s, "BorderHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAimTargetPos_d, "AimTargetPos");
}

}  // namespace uking::ai
