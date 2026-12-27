#include "Game/Actor/Action/actionTeleportTargetFrontInAir.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TeleportTargetFrontInAir::TeleportTargetFrontInAir(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

TeleportTargetFrontInAir::~TeleportTargetFrontInAir() = default;

bool TeleportTargetFrontInAir::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TeleportTargetFrontInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    act::disableActorPhysicsAndTargeting(actor, &mPhysicsState, false, false);
    if (auto* lod = actor->getLodState())
        lod->getFlags26().setBit(0);

    mPhase = Phase::WarpToTarget;
    mTeleportPos = sead::Vector3f::zero;
    if (!actor->getCharacterController() && !actor->getMainBody()) {
        mPhase = Phase::Stop;
        setFailed();
    }
}

void TeleportTargetFrontInAir::leave_() {
    act::restoreActorPhysicsAndTargeting(mActor, &mPhysicsState, false);
    if (auto* lod = mActor->getLodState())
        lod->getFlags26().resetBit(0);
}

void TeleportTargetFrontInAir::loadParams_() {
    getStaticParam(&mDistMin_s, "DistMin");
    getStaticParam(&mDistMax_s, "DistMax");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

void TeleportTargetFrontInAir::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the original also clears an unused fifth argument before calling
// makeMtxFromForwardAndUp, which only uses the output matrix and three input vectors.
void TeleportTargetFrontInAir::faceEnemyTarget() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    sead::Vector3f dir = *ai::getEnemyTargetPos(mActor) - mActor->getMtx().getTranslation();
    dir.normalize();
    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, dir, sead::Vector3f::ey, sead::Vector3f::zero);
    cc->setMtxForRotation(mtx);
}

}  // namespace uking::action
