#include "Game/Actor/AI/aiMetalObjectBuried.h"

#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <mc/seadCoreInfo.h>

#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/MagneMgr.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// Message 0x03000007: sent when the object should stop being operated and go back to sleep.
static constexpr u32 cSleepMessageType = 0x03000007;

// Tolerance used when checking whether the ground normal points along the actor's up vector.
static constexpr float cGroundNormalDotEpsilon = -4.3711388e-08f;

MetalObjectBuried::MetalObjectBuried(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MetalObjectBuried::~MetalObjectBuried() = default;

bool MetalObjectBuried::init_(sead::Heap* heap) {
    mIsAboveGround = false;
    return true;
}

void MetalObjectBuried::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    mBodyRadius = 0.0f;

    if (!actor->getMapObject())
        mIsAboveGround = false;

    if (*mIsInGround_m && !mIsAboveGround) {
        disableCollisionAndChangeToUndergroundChild();
        return;
    }

    ksys::act::enableAllAttClients(actor);
    if (*mIsInGround_m) {
        if (auto* physics = actor->getPhysics())
            physics->resetRigidBodyMotion();
    }

    mHasEmittedDigOutEffect = true;
    mIsPullingOut = false;
    mIsAboveGround = true;
    changeChild("地上");
}

void MetalObjectBuried::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MetalObjectBuried::loadParams_() {
    getStaticParam(&mPullOutSpeed_s, "PullOutSpeed");
    getStaticParam(&mCheckGroundRadiusScale_s, "CheckGroundRadiusScale");
    getStaticParam(&mIsIgnoreResistanceArea_s, "IsIgnoreResistanceArea");
    getStaticParam(&mIsCheckGrabYPosFix_s, "IsCheckGrabYPosFix");
    getStaticParam(&mIsCheckSelfY_s, "IsCheckSelfY");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

void MetalObjectBuried::disableCollisionAndChangeToUndergroundChild() {
    auto* actor = getActor();
    ksys::act::disableAllAttClients(actor);

    if (auto* body = actor->getMainBody()) {
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        const sead::Vector3f size = aabb.getMax() - aabb.getMin();
        mBodyRadius = size.length() * 0.5f;
    }

    mHasEmittedDigOutEffect = false;
    mIsPullingOut = false;
    changeChild("地中");
}

// NON_MATCHING: register allocation and instruction scheduling differ throughout; the same calls
// are made in the same order with the same conditions and the same values are stored. The original
// also evaluates two unused values (the actor's velocity length and the current core id); the
// compiler eliminates the side-effect-free velocity length while the core id calls remain.
void MetalObjectBuried::calc_() {
    if (!isCurrentChild("地中") || mBodyRadius <= 0.0f)
        return;

    auto* actor = getActor();

    auto* magne_component = actor->getMagneComponent();
    if (magne_component && !mIsPullingOut) {
        if (magne_component->isMagneGrabbed()) {
            auto* magne_mgr = MagneMgr::instance();
            if (magne_mgr && (magne_mgr->isNotGrabbingOrFarMaybe() || *mIsIgnoreResistanceArea_s)) {
                const sead::Vector3f force_pos = magne_mgr->getMagneForcePos();
                sead::Vector3f hit_position;
                sead::Vector3f hit_normal;
                float distance;
                if (raycastGroundTowardTarget(1.6f, &hit_position, &hit_normal, &distance,
                                              force_pos)) {
                    hit_normal.normalize();
                    mIsPullingOut = true;
                    mTargetPos = actor->getMtx().getTranslation();
                    mPullOutDir = hit_normal;
                    if (!mHasEmittedDigOutEffect) {
                        eft::Effect effect{};
                        ksys::xlink::xlinkSearchAndEmit(actor, "DigOut",
                                                        ksys::xlink::SearchType::Both, &effect);
                        effect.setPos(hit_position);
                        mHasEmittedDigOutEffect = true;
                    }
                } else if (distance > mBodyRadius * 3.0f) {
                    magne_mgr->requestCancelMagneGrab();
                }
            }
        }
    }

    if (!mIsPullingOut)
        return;

    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const float target_dist = (mTargetPos - actor_pos).length();

    const sead::Vector3f target = actor_pos + mPullOutDir * 3.0f * mBodyRadius;
    if (target_dist >= mBodyRadius * 2.0f ||
        !raycastGroundTowardTarget(1.0f, nullptr, nullptr, nullptr, target)) {
        ksys::act::enableAllAttClients(actor);
        if (*mIsInGround_m) {
            if (auto* physics = actor->getPhysics())
                physics->resetRigidBodyMotion();
        }

        mHasEmittedDigOutEffect = true;
        mIsPullingOut = false;
        mIsAboveGround = true;
        changeChild("地上");
        return;
    }

    static_cast<void>(actor->getVelocity().length());
    static_cast<void>(sead::CoreInfo::getCurrentCoreId());

    sead::Vector3f velocity = mPullOutDir * *mPullOutSpeed_s;
    static_cast<ksys::act::WeaponBase*>(actor)->setVelocity(velocity);
}

// NON_MATCHING: register allocation, instruction scheduling and the grouping of the vector
// component stores differ; all branches (including the zero-direction early-out) are present. The
// same ray casts are issued with the same contact layers, system group handler, normal checking
// modes and start/end points, and the same values are returned.
bool MetalObjectBuried::raycastGroundTowardTarget(float scale, sead::Vector3f* hit_position,
                                                  sead::Vector3f* hit_normal, float* distance,
                                                  const sead::Vector3f& target) {
    auto* actor = getActor();
    sead::Vector3f dir = target - actor->getMtx().getTranslation();
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)
        return false;

    const float dist = dir.normalize();
    if (distance)
        *distance = dist;

    if (dist <= mBodyRadius * *mCheckGroundRadiusScale_s)
        return false;

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.setSystemGroupHandler(
        act::getActorPhysicsSystemGroupHandler(actor, ksys::phys::ContactLayerType::Entity));
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::BackFace);

    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const float radius = mBodyRadius * scale;
    const bool flipped = *mIsCheckGrabYPosFix_s && target.y < actor_pos.y;

    sead::Vector3f start;
    sead::Vector3f end;
    if (flipped) {
        start = actor_pos + dir * radius;
        end = actor_pos - dir * radius;
    } else {
        start = actor_pos - dir * radius;
        end = actor_pos + dir * radius;
    }
    query.setStartAndEnd(start, end);

    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        if (hit_position)
            query.getHitPosition(hit_position);

        if (hit_normal) {
            query.getHitNormal(hit_normal);
            hit_normal->negate();
            if (*mIsCheckSelfY_s) {
                sead::Vector3f up = actor->getMtx().getBase(1);
                up.normalize();
                if (up.dot(*hit_normal) < cGroundNormalDotEpsilon)
                    return false;
            }
        }
        return true;
    }

    if (!*mIsCheckGrabYPosFix_s)
        return false;

    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);
    if (flipped) {
        start = actor_pos - dir * radius;
        end = actor_pos + dir * radius;
    } else {
        start = actor_pos + dir * radius;
        end = actor_pos - dir * radius;
    }
    query.setStartAndEnd(start, end);

    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    if (hit_position)
        query.getHitPosition(hit_position);

    if (hit_normal) {
        query.getHitNormal(hit_normal);
        if (*mIsCheckSelfY_s) {
            sead::Vector3f up = actor->getMtx().getBase(1);
            up.normalize();
            if (up.dot(*hit_normal) < cGroundNormalDotEpsilon)
                return false;
        }
    }
    return true;
}

bool MetalObjectBuried::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cSleepMessageType)
        return false;

    auto* actor = getActor();
    if (*mEnableRevival_m) {
        actor->becomePreActor(1, ksys::act::BaseProc::DeleteReason::Normal);
    } else {
        actor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
    return true;
}

}  // namespace uking::ai
