#include "Game/Actor/AI/aiPriestBossLineFormationRush.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PriestBossLineFormationRush::PriestBossLineFormationRush(const InitArg& arg)
    : PriestBossFormation(arg) {}

PriestBossLineFormationRush::~PriestBossLineFormationRush() = default;

bool PriestBossLineFormationRush::init_(sead::Heap* heap) {
    return PriestBossFormation::init_(heap);
}

void PriestBossLineFormationRush::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossFormation::enter_(params);

    if (auto* character_controller = mActor->getCharacterController())
        character_controller->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);

    changeToWait();
}

void PriestBossLineFormationRush::calc_() {
    PriestBossFormation::calc_();

    if (!isCurrentChild("攻撃"))
        return;

    // The clones collide with nothing while they rush at the player.
    setContactNoneOrEnableNPCLayer(false);

    auto* child = getCurrentChild();
    child->setDynamicParam(*uking::ai::getEnemyTargetCenterPos(mActor), "TargetPos");
}

// NON_MATCHING: codegen only. The original materialises the run direction in its stack frame
// while the normalize and rotate math runs (it spills the direction across the out-of-line sqrt
// calls); ours keeps it in callee-saved registers, so the function is a little smaller. The
// operations, the random values and the resulting position are identical.
bool PriestBossLineFormationRush::checkFormationStepFinished() {
    if (isCurrentChild("攻撃")) {
        auto* child = getCurrentChild();
        if (child && (child->isFinished() || child->isFailed())) {
            ksys::act::ai::InlineParamPack pack;

            // Pick a run-through position in front of the clone, with a random heading and
            // distance, so that the clone keeps running past the player after its attack.
            sead::Vector3f run_dir = mActor->getMtx().getBase(2);
            run_dir.normalize();
            run_dir.y = 0.0f;
            run_dir.normalize();

            sead::Quatf run_rot;
            run_rot.setAxisAngle(sead::Vector3f::ey,
                                 sead::GlobalRandom::instance()->getF32Range(-45.0f, 45.0f));
            run_dir.rotate(run_rot);

            const f32 run_distance = sead::GlobalRandom::instance()->getF32Range(7.0f, 10.0f);
            const sead::Vector3f run_pos =
                mActor->getMtx().getTranslation() + run_dir * run_distance;

            pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
            pack.addVec3(run_pos, "MoveTargetPos", -1);
            changeChild("突進後駆け抜け", &pack);
        }
    }

    return PriestBossFormation::checkFormationStepFinished();
}

void PriestBossLineFormationRush::changeToPreAttack() {
    // Play the unit's limp animation while the clones prepare their rush.
    sead::FixedSafeString<16> unit_name;
    unit_name.format("%d", getUnitNumber());
    mActor->getASList()->goLimpFromHeadShotMaybe(0x2f, unit_name, 0);
    changeChild("攻撃前", nullptr);
}

void PriestBossLineFormationRush::leave_() {
    PriestBossFormation::leave_();
}

void PriestBossLineFormationRush::loadParams_() {
    PriestBossFormation::loadParams_();
}

}  // namespace uking::ai
