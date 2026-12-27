#include "Game/Actor/Action/actionSwimEnemyBlownOffBase.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {

f32 getJumpSpeed(ksys::act::Actor* actor, f32 height) {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    gravity = gravity * (1.0f / 900.0f);
    return act::calcJumpSpeedForHeightMaybe(height, &gravity);
}

}  // namespace

SwimEnemyBlownOffBase::SwimEnemyBlownOffBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SwimEnemyBlownOffBase::~SwimEnemyBlownOffBase() = default;

bool SwimEnemyBlownOffBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: Gravity scaling and the three launch velocity components are scheduled differently.
void SwimEnemyBlownOffBase::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mAS_s.cstr(), false, 0, 0, -1.0f);
    sead::Vector3f dir;
    getBlownOffDir(dir);
    auto* damage_mgr = act::getDamageMgrDerived(mActor);
    const f32 scale = damage_mgr ? act::getAttackerWeaponImpactScale(damage_mgr) : 1.0f;
    if (auto* cc = mActor->getCharacterController()) {
        if (cc->getState() != 0) {
            cc->setMotionType(ksys::act::MotionType::InAir);
            const f32 height = *mBlownHeight_s;
            const f32 speed = getJumpSpeed(mActor, height);
            auto velocity = dir * *mSpeed_s * scale;
            velocity -= cc->mGravityDir * speed;
            act::setCharacterControllerFrameVelocity(cc, velocity);
        } else {
            cc->setJumping(true);
            cc->setJumpHeight(*mBlownHeight_s);
            act::setCharacterControllerFrontDir(cc, dir);
            act::setCharacterControllerMoveSpeedPerFrame(cc, scale * *mSpeed_s);
        }
        cc->clearIgnoreImpulses(false);
    }
    mSkipFirstCalc = true;
}

void SwimEnemyBlownOffBase::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->clearIgnoreImpulses(true);
}

void SwimEnemyBlownOffBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mBlownHeight_s, "BlownHeight");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mUseKnockbackDir_s, "UseKnockbackDir");
    getStaticParam(&mAS_s, "AS");
}

void SwimEnemyBlownOffBase::calc_() {
    if (mSkipFirstCalc) {
        mSkipFirstCalc = false;
        return;
    }
    updateBlownOffMotion();
}

bool SwimEnemyBlownOffBase::isSinkingBelowFloatDepth() const {
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - pos_y;
    }
    return depth >= *mInWaterDepth_s + *mFloatDepth_s && mActor->getVelocity().y < 0.0f;
}

bool SwimEnemyBlownOffBase::isActorOnGround() const {
    auto* cc = mActor->getCharacterController();
    if (cc && cc->isOnGround())
        return true;
    return false;
}

void SwimEnemyBlownOffBase::updateBlownOffMotion() {
    if (auto* cc = mActor->getCharacterController()) {
        const f32 ratio = *mPosReduceRatio_s;
        act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey, ratio);
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
    }
}

void SwimEnemyBlownOffBase::getBlownOffDir(sead::Vector3f& dir) const {
    if (auto* damage_mgr = act::getDamageMgrDerived(mActor)) {
        if (*mUseKnockbackDir_s)
            damage_mgr->getDamageDirection(&dir);
        else
            damage_mgr->getDamageDirNormalized(&dir);
    } else {
        dir.set(sead::Vector3f::ez);
    }
}

}  // namespace uking::action
