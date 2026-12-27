#include "Game/Actor/AI/aiWithoutWeaponArrow.h"

#include "Game/Actor/System/actActorAtk.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WithoutWeaponArrow::WithoutWeaponArrow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WithoutWeaponArrow::~WithoutWeaponArrow() = default;

bool WithoutWeaponArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WithoutWeaponArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WithoutWeaponArrow::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WithoutWeaponArrow::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mStickTime_s, "StickTime");
    getStaticParam(&mAccel_s, "Accel");
    getStaticParam(&mAimSpeed_s, "AimSpeed");
    getStaticParam(&mFallAccel_s, "FallAccel");
    getStaticParam(&mFallAimSpeed_s, "FallAimSpeed");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mAtRange_s, "AtRange");
    getStaticParam(&mAtImpulse_s, "AtImpulse");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mReflectDamageRate_s, "ReflectDamageRate");
    getStaticParam(&mCanReflect_s, "CanReflect");
    getStaticParam(&mIsReflectToParent_s, "IsReflectToParent");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsBreakIceBlock_s, "IsBreakIceBlock");
    getStaticParam(&mIsAtHitPlayerIgnore_s, "IsAtHitPlayerIgnore");
    getStaticParam(&mIsDeleteAtHit_s, "IsDeleteAtHit");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mCallHitSEKey_s, "CallHitSEKey");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
    getStaticParam(&mTransOffset_s, "TransOffset");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

void WithoutWeaponArrow::shoot(const sead::Vector3f& velocity, bool is_shoot_by_player,
                               const char* child_name) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(velocity, "FirstSpeed", -1);
    pack.addFloat(getAccel(), "Accel", -1);
    pack.addFloat(getAimSpeed(), "AimSpeed", -1);

    sead::Vector3f target;
    mActor->getMtx().getTranslation(target);
    mShootPos = target;
    if (ksys::util::isVectorInvalid(target))
        target = sead::Vector3f::zero;
    target += velocity * 1000.0f;
    pack.addVec3(target, "TargetPos", -1);
    pack.addBool(is_shoot_by_player, "IsShootByPlayer", -1);
    pack.addFloat(*mGravity_s, "Gravity", -1);
    pack.addFloat(*mFallAccel_s, "FallAccel", -1);
    pack.addFloat(*mFallAimSpeed_s, "FallAimSpeed", -1);

    if (is_shoot_by_player)
        pack.addFloat(*mAttackPower_m * *mReflectDamageRate_s, "AtPoint", -1);
    else
        pack.addFloat(*mAttackPower_m, "AtPoint", -1);
    pack.addFloat(*mAtRange_s, "AtRange", -1);
    pack.addFloat(*mAtImpulse_s, "AtImpulse", -1);
    pack.addFloat(*mAtImpact_s, "AtImpact", -1);
    pack.addInt(getAtAttr(), "AtAttr", -1);
    pack.addInt(*mAtMinDamage_m, "AtMinDamage", -1);
    pack.addVec3(sead::Vector3f::zero, "RelativeVel", -1);
    pack.addBool(false, "IsReInitShoot", -1);

    if (auto* body = mActor->getMainBody()) {
        body->setLinearVelocity(velocity);
        body->setGravityFactor(0.0f);
        if (!body->isAddedToWorld()) {
            auto mtx = mActor->getMtx();
            if (ksys::util::isMatrixInvalid(mtx))
                mtx.makeIdentity();
            body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
            body->addToWorld();
        }
    }
    changeChild(child_name, &pack);
}

// NON_MATCHING: The loop index and hit flag are zeroed in the opposite order. The temporary
// MessageType uses a different stack slot; the dispatcher copies its value before returning.
bool WithoutWeaponArrow::checkAttackInfoHits(bool* hit_special_actor, bool* hit_player) {
    if (!act::hasAttackInfo(mActor))
        return false;

    const s32 num = act::getNumAttackInfo(mActor);
    bool hit = false;
    for (s32 i = 0; i < num; ++i) {
        auto* info = act::getAttackInfo(mActor, i);
        if (!info)
            continue;

        auto* link = &info->mProcLink;
        if (*mIsBreakIceBlock_s && ksys::act::hasTag(link, ksys::act::tags::IsIceMakerBlock)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(link, &accessor);
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(0x08000004), nullptr, true);
            *hit_special_actor = true;
        }
        if (ksys::act::isPlayerProfile(link))
            *hit_player = true;
        hit = true;
    }
    return hit;
}

void WithoutWeaponArrow::onHit() {
    if (!mCallHitSEKey_s.isEmpty())
        ksys::snd::searchAndEmitSLink(mActor, mCallHitSEKey_s.cstr(), false);

    if (getStickTime() == 0) {
        deleteOrSleep();
        return;
    }

    mStickTimer.reset(getStickTime());
    if (auto* body = mActor->getMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setGravityFactor(0.0f);
    }
    changeChild("刺さる");
    ksys::act::disableAllAttClients(mActor);
}

bool WithoutWeaponArrow::shouldStick() {
    return true;
}

void WithoutWeaponArrow::deleteOrSleep() {
    if (*mIsDelete_s)
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    else
        mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

s32 WithoutWeaponArrow::getAtAttr() {
    return mAtAttr;
}

f32 WithoutWeaponArrow::getAccel() {
    return *mAccel_s;
}

f32 WithoutWeaponArrow::getAimSpeed() {
    return *mAimSpeed_s;
}

s32 WithoutWeaponArrow::getAttackPower() {
    return *mAttackPower_m;
}

s32 WithoutWeaponArrow::getAtMinDamage() {
    return *mAtMinDamage_m;
}

bool WithoutWeaponArrow::hasReflected() {
    return mHasReflected;
}

s32 WithoutWeaponArrow::getStickTime() {
    return *mStickTime_s;
}

bool WithoutWeaponArrow::isInShootState() {
    return isCurrentChild("発射");
}

}  // namespace uking::ai
