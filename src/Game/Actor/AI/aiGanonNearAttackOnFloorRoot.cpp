#include "Game/Actor/AI/aiGanonNearAttackOnFloorRoot.h"

#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

GanonNearAttackOnFloorRoot::GanonNearAttackOnFloorRoot(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GanonNearAttackOnFloorRoot::~GanonNearAttackOnFloorRoot() = default;

bool GanonNearAttackOnFloorRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonNearAttackOnFloorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    // Keep the beam attack out of the draw if the previous floor was attacked with it.
    if (*mIsPrevBeam_d)
        mAttackType = AttackType::Beam;

    selectAttackChild();
}

void GanonNearAttackOnFloorRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool GanonNearAttackOnFloorRoot::isFinished() const {
    auto* child = getCurrentChild();
    if (child && child->isFinished())
        return true;

    return false;
}

bool GanonNearAttackOnFloorRoot::isFailed() const {
    auto* child = getCurrentChild();
    if (child && child->isFailed())
        return true;

    return false;
}

// NON_MATCHING: the parity test of the random draw in the counter branch is emitted as a branch
// on the opposite outcome, with the two follow-up calls swapped accordingly; the candidate count,
// the weights, the draw and the selected attack are identical.
void GanonNearAttackOnFloorRoot::selectAttackChild() {
    // The number of attacks the boss may pick from. The attack that was used last time is
    // left out so that it is not picked twice in a row.
    s32 num_candidates;
    if (mAttackType == AttackType::ShockWave) {
        num_candidates = 3;
    } else {
        // Switch to the shock wave attack once the target is close enough.
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        if (dx * dx + dz * dz < *mNearDist_s * *mNearDist_s) {
            changeToShockWaveChild();
            return;
        }

        num_candidates = mAttackType == AttackType::None ? 3 : 2;
    }

    // The beam attack is only offered once the boss has enabled it.
    if (auto* last_boss = sead::DynamicCast<uking::act::LastBoss>(mActor)) {
        if (last_boss->mStateFlags.isOnBit(1) && mAttackType != AttackType::Beam)
            ++num_candidates;
    }

    const s32 total = num_candidates * 10;
    const s32 r = sead::GlobalRandom::instance()->getU32(total);

    const s32 wGreatSword = mAttackType != AttackType::GreatSword ? 10 : 0;
    const s32 wSmallSword = mAttackType != AttackType::SmallSword ? 10 : 0;
    const s32 wSideAttack = mAttackType != AttackType::SideAttack ? 10 : 0;

    if (*mIsCounter_d) {
        // The small sword attack is never used to counter; alternate between the great sword
        // attack and the side attack instead.
        if (mAttackType != AttackType::GreatSword &&
            (mAttackType == AttackType::SideAttack || (r & 1) == 0))
            changeToGreatSwordChild();
        else
            changeToSideAttackChild();
        return;
    }

    if (r < wGreatSword) {
        changeToGreatSwordChild();
        return;
    }

    if (r < wSmallSword + wGreatSword) {
        changeToSmallSwordChild();
        return;
    }

    if (r < wGreatSword + wSmallSword + wSideAttack) {
        changeToSideAttackChild();
        return;
    }

    mAttackType = AttackType::Beam;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("ビーム攻撃", &params);
}

void GanonNearAttackOnFloorRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    // Stop the boss from spinning while the shock wave attack is running.
    if (isCurrentChild("衝撃波")) {
        if (auto* cc = mActor->getCharacterController())
            cc->setAngularVelocity(sead::Vector3f::zero);
    }
}

void GanonNearAttackOnFloorRoot::changeToGreatSwordChild() {
    mAttackType = AttackType::GreatSword;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(false, "IsMoveSide", -1);
    changeChild("大剣攻撃", &params);
}

void GanonNearAttackOnFloorRoot::changeToSmallSwordChild() {
    mAttackType = AttackType::SmallSword;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(false, "IsMoveSide", -1);
    changeChild("小剣攻撃", &params);
}

void GanonNearAttackOnFloorRoot::changeToSideAttackChild() {
    mAttackType = AttackType::SideAttack;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(false, "IsMoveSide", -1);
    changeChild("大剣横攻撃", &params);
}

void GanonNearAttackOnFloorRoot::changeToShockWaveChild() {
    mAttackType = AttackType::ShockWave;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addBool(false, "IsMoveSide", -1);
    changeChild("衝撃波", &params);

    // Flag the shock wave attack on the boss.
    if (auto* last_boss = sead::DynamicCast<uking::act::LastBoss>(mActor))
        last_boss->mStateFlags.setBit(13);
}

void GanonNearAttackOnFloorRoot::loadParams_() {
    getStaticParam(&mNearDist_s, "NearDist");
    getDynamicParam(&mIsCounter_d, "IsCounter");
    getDynamicParam(&mIsPrevBeam_d, "IsPrevBeam");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
