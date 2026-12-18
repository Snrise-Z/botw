#include "Game/Actor/AI/aiLynelArrowBattle.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

LynelArrowBattle::LynelArrowBattle(const InitArg& arg) : EnemyBattle(arg) {}

LynelArrowBattle::~LynelArrowBattle() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool LynelArrowBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void LynelArrowBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mRemainingAttackCount = *mAttackCount_s;
    EnemyBattle::enter_(params);
}

void LynelArrowBattle::leave_() {
    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;

    {
        // Put the bow back in its resting state.
        uking::act::Weapon::ActionRequest request;
        request.action = 5;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    EnemyBattle::leave_();
}

void LynelArrowBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackCount_s, "AttackCount");
    getStaticParam(&mFrontCheckBoneName_s, "FrontCheckBoneName");
    getStaticParam(&mFrontDirFromBone_s, "FrontDirFromBone");
}

void LynelArrowBattle::calc_() {
    EnemyBattle::calc_();
}

bool LynelArrowBattle::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!getCurrentChild()->isFinished())
        return false;
    if (*mAttackCount_s < 1)
        return false;
    return mRemainingAttackCount < 1;
}

void LynelArrowBattle::changeToBattlePrepare() {
    EnemyBattle::changeToBattlePrepare();
}

void LynelArrowBattle::changeToBattleAttack() {
    mRemainingAttackCount--;
    EnemyBattle::changeToBattleAttack();
}

bool LynelArrowBattle::isReadyToAttack() {
    return true;
}

// NON_MATCHING: pure codegen difference. The two halves of the bone access key validity check are
// tested in the opposite order (this build compares the bone index first and the unit index
// second), the sign-extended unit index is applied as a scaled addressing offset instead of being
// shifted into an index register beforehand, and the final dot product pairs the components in a
// different order; the tests performed and the values computed are identical.
bool LynelArrowBattle::isTargetInAttackAngle() {
    // The direction the attack covers on the ground plane.
    sead::Vector3f front_dir(0.0f, 0.0f, 0.0f);

    if (!mFrontCheckBoneName_s.isEmpty()) {
        auto* model = mActor->getModel();
        const gsys::BoneAccessKey key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mFrontCheckBoneName_s));
        if (key.isValid()) {
            sead::Matrix34f bone_mtx;
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                    key.bone_index);

            // Project the configured direction onto the bone's horizontal axes.
            front_dir = *mFrontDirFromBone_s;
            front_dir.rotate(bone_mtx);
            front_dir.y = 0.0f;
            front_dir.normalize();
        }
    }

    if (front_dir.x == 0.0f && front_dir.y == 0.0f && front_dir.z == 0.0f)
        uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

    sead::Vector3f target_pos;
    getTargetPos(&target_pos);

    sead::Vector3f dir = target_pos - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    return dir.dot(front_dir) >= sead::Mathf::cos(*mAttackAngle_s);
}

}  // namespace uking::ai
