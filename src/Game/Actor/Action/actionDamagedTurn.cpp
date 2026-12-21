#include "Game/Actor/Action/actionDamagedTurn.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DamagedTurn::DamagedTurn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DamagedTurn::~DamagedTurn() = default;

bool DamagedTurn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DamagedTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mActor->getDamageMgr());
    if (!damage_mgr) {
        setFailed();
        return;
    }

    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    // The actor turns away from the direction the damage came from.
    damage_mgr->getDamageDirNormalized(&mDir);
    mDir = -mDir;

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void DamagedTurn::leave_() {
    ksys::act::ai::Action::leave_();
}

void DamagedTurn::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: codegen only. The negated gravity components are kept on the stack across the
// square root call while the original keeps them in callee-saved registers, and the loads of the
// position reduction ratio and of the actor pointer are scheduled in a different order; the values
// computed and stored are identical.
void DamagedTurn::calc_() {
    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, mActor);
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    uking::act::rotateMatrixTowardsDir(&mRotationMtx, mDir, up_dir, true, *mRotRatio_s,
                                       *mRotSpeed_s, *mRotSpeed_s * 0.1f);
    uking::act::setActorRotationMatrix(&mRotationMtx, mActor);

    // Damp the horizontal velocity except along the actor's up direction.
    uking::act::dampHorizontalLinearVelocity(mActor, -up_dir, *mPosReduceRatio_s);

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
