#include "Game/Actor/Action/actionThrown.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHeldState.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

// NON_MATCHING: codegen differences only. The stores that initialise the members (the two
// SafeString objects, the damage callback, the saved damping values and the element flag) are
// emitted in a different order; the stored values are identical.
Thrown::Thrown(const InitArg& arg) : ActionEx(arg) {}

// NON_MATCHING: codegen differences only. One instruction differs: the actor pointer is read
// from the action again before the call to getConnectedCalcParent, while this build passes the
// copy it already holds in a register. Every call, condition and stored value is otherwise
// identical; mActor is read directly at the call sites where the original reloads it.
void Thrown::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);

    auto* actor = mActor;

    // The held state reports whether the player is currently throwing the actor.
    const auto* held_state = actor->getHeldState();
    const bool is_shoot_by_player = held_state && held_state->mIsShootByPlayer;

    actor->getDrawDistanceFlags().setBit(0);
    mDamageReactionLevel = -1;

    if (!mAS_s.isEmpty())
        playAS(mAS_s.cstr(), true, 0, 0, -1.0f);

    if (*mIsOnImpact_s && !is_shoot_by_player) {
        const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
        const s32 damage = static_cast<s32>(static_cast<f32>(attack->mPower.ref()));

        // The Liftable parameter can override the reaction level from the action's parameters.
        const ksys::res::GParamListObjectLiftable* liftable = nullptr;
        if (auto* param = mActor->getParam()) {
            if (auto* gparam = param->getRes().mGParamList)
                liftable = gparam->getLiftable();
        }

        s32 reaction_level;
        if (liftable && liftable->mThrowReactionLevel.ref() >= 0) {
            reaction_level = *mReactionLevel_s;
        } else if (*mReactionLevel_s >= 0) {
            reaction_level = *mReactionLevel_s;
        } else {
            reaction_level = (damage - 1) / 4;
            reaction_level = sead::Mathi::min(reaction_level, 2);
            if (damage < -2)
                reaction_level = 0;
        }

        ai::startThrownPhysics(actor, damage, reaction_level, true, false, *mIsForceOnly_s, false);
    }

    mIsSkipThrowUpdate = true;
    mIsThrowUpdateDone = false;

    if (!is_shoot_by_player) {
        act::setPhysicsGroupHandlerFromActor(
            actor, sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcParent()));
    }

    if (auto* chemical = actor->getChemicalStuff()) {
        // Bit 6 of the chemical flags is the "element enabled" flag that setElementEnabled sets.
        mWasElementEnabled = (chemical->mFlags >> 6) & 1;
        chemical->setElementEnabled(true);
    }

    ksys::phys::RigidBody* body = actor->getMainBody();
    if (mActor->getCharacterController())
        body = nullptr;

    if (body) {
        mLinearDamping = body->getLinearDamping();
        mAngularDamping = body->getAngularDamping();
    }

    if (ksys::act::isPlayerProfile(
            sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent()))) {
        mIsHeldByPlayer = true;
        if (is_shoot_by_player)
            mIsHeldByPlayer = false;
    } else {
        if (body) {
            body->setLinearDamping(0.0f);
            body->setAngularDamping(0.0f);
        }
        mIsHeldByPlayer = false;
    }

    if (sead::DynamicCast<uking::act::DamageManagerBase>(mActor->getDamageMgr()))
        ai::addDamageCallback(mActor, 4, &mDamageCallback);

    if (!ksys::act::isEnemyProfile(actor))
        actor->setFlag(ksys::act::Actor::ActorFlag::IsInAir, true);
}

void Thrown::leave_() {
    auto* actor = mActor;

    actor->resetConnectedCalcParent(false);
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);

    if (*mIsOnImpact_s)
        ai::stopThrownPhysics(actor);

    if (auto* chemical = actor->getChemicalStuff())
        chemical->setElementEnabled(mWasElementEnabled);

    uking::act::restorePhysicsGroupHandler(actor);

    if (!actor->getCharacterController()) {
        if (auto* body = actor->getMainBody()) {
            body->setLinearDamping(mLinearDamping);
            body->setAngularDamping(mAngularDamping);
        }
    }

    ai::removeDamageCallbackTiming(actor, &mDamageCallback);

    if (!ksys::act::isEnemyProfile(actor))
        actor->setFlag(ksys::act::Actor::ActorFlag::IsInAir, false);
}

void Thrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mIsOnImpact_s, "IsOnImpact");
    getStaticParam(&mAS_s, "AS");
    getStaticParam(&mThrownKey_s, "ThrownKey");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mTargetDir_d, "TargetDir");
}

// NON_MATCHING: codegen differences only. The x and y components of the angular velocity are
// allocated to the opposite float registers during the rotation speed scaling and the matrix
// rotation, and the rotation vector read from the Liftable parameters is kept in registers
// instead of being copied to the stack first. The computed values are identical.
void Thrown::calc_() {
    auto* actor = mActor;

    if (mIsSkipThrowUpdate) {
        mIsSkipThrowUpdate = false;
    } else if (!mIsThrowUpdateDone) {
        if (mIsHeldByPlayer && isLanded()) {
            uking::act::dampLinearVelocity(mActor, 0.5f);
        } else {
            sead::Vector3f velocity = *mTargetDir_d;
            if (auto* held_state = actor->getHeldState();
                held_state && held_state->mHasThrowTarget) {
                ai::calcCarriedThrowVelocity(actor, &velocity);
            } else {
                velocity *= *mPower_d / static_cast<f32>(ksys::act::getThrownMass(actor));
            }

            auto* weapon = static_cast<ksys::act::WeaponBase*>(actor);
            weapon->setVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));
            weapon->setAngularVelocity(const_cast<sead::Vector3f&>(sead::Vector3f::zero));

            // The rotation speeds are per-frame values, so they are scaled by the frame rate the
            // parameters are defined for.
            constexpr f32 cFrameRate = 1.0f / 30.0f;
            sead::Vector3f ang_velocity = *mRotSpd_s * cFrameRate;
            if (auto* param = actor->getParam()) {
                if (auto* gparam = param->getRes().mGParamList) {
                    if (const auto* liftable = gparam->getLiftable()) {
                        ang_velocity = liftable->mThrownRotSpd.ref();
                        ang_velocity.x = sead::Mathf::deg2rad(ang_velocity.x);
                        ang_velocity.y = sead::Mathf::deg2rad(ang_velocity.y);
                        ang_velocity.z = sead::Mathf::deg2rad(ang_velocity.z);
                        ang_velocity *= cFrameRate;
                    }
                }
            }
            ang_velocity.rotate(actor->getMtx());

            applyThrowVelocity(actor, velocity, ang_velocity);

            actor->resetConnectedCalcParent(false);
            actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
            mIsThrowUpdateDone = true;
        }
    }

    if (isLanded() || actor->getInWater())
        setFinished();
}

// NON_MATCHING: codegen differences only. The end iterator in the contact point check is built
// by an out-of-line call to ContactPointInfo::Iterator's IsEnd constructor in this build instead
// of being inlined into the index comparison, which adds that call and a larger stack frame.
// The compared values are identical.
bool Thrown::isLanded() const {
    auto* actor = mActor;

    // While the throw update is still pending, actors tagged with Unk_0xe7a472d6 are never
    // considered landed.
    if ((mIsSkipThrowUpdate || !mIsThrowUpdateDone) &&
        ksys::act::hasTag(actor, ksys::act::tags::Unk_0xe7a472d6))
        return false;

    ksys::phys::ContactPointInfo* contact_info = nullptr;
    if (auto* cc = actor->getCharacterController()) {
        contact_info = cc->getContactPointInfo();
    } else if (auto* body = actor->getMainBody()) {
        contact_info = body->getContactPointInfo();
    }
    if (contact_info && contact_info->getNumContactPoints() != 0 &&
        contact_info->begin() != contact_info->end())
        return true;

    if (auto* damage_mgr = uking::act::getDamageMgrDerived(actor);
        damage_mgr && uking::act::isThrownHitDamageTypeMaybe(damage_mgr->getDamageType()))
        return true;

    if (uking::act::hasSteepContact(actor, false))
        return true;
    if (uking::act::isBgGroundHit(actor, false))
        return true;
    return uking::act::hasBodyHitsForActor(actor, false);
}

void Thrown::applyThrowVelocity(ksys::act::Actor* actor, sead::Vector3f& velocity,
                                sead::Vector3f& ang_velocity) {
    if (!mThrownKey_s.isEmpty()) {
        const auto* held_state = mActor->getHeldState();
        if (held_state && !held_state->mIsShootByPlayer) {
            ksys::xlink::xlinkSearchAndEmit(mActor, mThrownKey_s.cstr(),
                                            ksys::xlink::SearchType::SLink, nullptr);
        }
    }

    auto* weapon = static_cast<ksys::act::WeaponBase*>(actor);
    weapon->setVelocity(velocity);
    weapon->setAngularVelocity(ang_velocity);
}

bool Thrown::isFinished() const {
    return ksys::act::ai::ActionBase::isFinished() || isLanded() || mActor->getInWater();
}

}  // namespace uking::action
