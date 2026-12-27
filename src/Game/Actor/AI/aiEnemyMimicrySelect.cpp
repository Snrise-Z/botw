#include "Game/Actor/AI/aiEnemyMimicrySelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

EnemyMimicrySelect::EnemyMimicrySelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyMimicrySelect::~EnemyMimicrySelect() = default;

bool EnemyMimicrySelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyMimicrySelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyMimicrySelect::changeToNormal(ksys::act::ai::InlineParamPack* params) {
    setChemicalPowerEnabledAndResetVoltage(mActor, true);
    enableOnlyLockOnAndAutoAimAttClients(mActor);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.resetBit(16);

    syncCharacterControllerTransformToActor();
    if (auto* controller = mActor->getCharacterController())
        controller->setStandingForm();
    changeChild("通常", params);
}

void EnemyMimicrySelect::leave_() {
    if (isCurrentChild("擬態"))
        *mIsStartResetMimicry_a = true;

    setChemicalPowerEnabledAndResetVoltage(mActor, true);
    enableOnlyLockOnAndAutoAimAttClients(mActor);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        if (!enemy->hasElementState(3))
            enemy->mInterestTargetFlags.resetBit(16);
    }

    syncCharacterControllerTransformToActor();
    if (auto* controller = mActor->getCharacterController())
        controller->setStandingForm();
}

// NON_MATCHING: Clang negates and spills the gravity vector earlier and copies the fallback
// up vector differently. The original also clears an unused argument to makeMtxFromForwardAndUp.
void EnemyMimicrySelect::syncCharacterControllerTransformToActor() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    sead::Vector3f forward;
    mActor->getMtx().getBase(forward, 2);
    forward.normalize();
    auto up = -controller->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, forward, up, mActor->getMtx().getTranslation());
    controller->setMtxForWarp(mtx);
}

void EnemyMimicrySelect::loadParams_() {
    getMapUnitParam(&mIsMimicry_m, "IsMimicry");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

}  // namespace uking::ai
