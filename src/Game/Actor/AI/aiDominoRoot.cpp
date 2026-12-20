#include "Game/Actor/AI/aiDominoRoot.h"

#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

namespace {

/// Points the ELink event held by @a handle at @a pos and gives it a unit scale.
void setEffectPos(xlink2::HandleELink& handle, const sead::Vector3f& pos) {
    auto* event = static_cast<xlink2::EventELink*>(handle.getEvent());
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto& param = event->getDelayEmitParam();
    param.position = pos;
    param.scale.set(1.0f, 1.0f, 1.0f);
    param.flag1.setBit(2);
}

}  // namespace

DominoRoot::DominoRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DominoRoot::~DominoRoot() = default;

bool DominoRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DominoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody()) {
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        mCheckHeight = aabb.getHalfSizeY() * 2.0f;
        body->setFrictionScale(*mFriction_s);
    }

    mCheckHeight *= *mCheckHeightRate_s;
    mHasHitGround = false;
    changeChild("待機", nullptr);
}

void DominoRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DominoRoot::loadParams_() {
    getStaticParam(&mPointVelTh_s, "PointVelTh");
    getStaticParam(&mLinearRate_s, "LinearRate");
    getStaticParam(&mAngRate_s, "AngRate");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreWater_s, "IsIgnoreWater");
    getMapUnitParam(&mIsBreakable_m, "IsBreakable");
    getMapUnitParam(&mEnableToEmitSpEffect_m, "EnableToEmitSpEffect");
}

// NON_MATCHING: codegen only - the pre-check of the contact point loop compares the beginning
// iterator against the stored end iterator where the original compares it against its own point
// count, the copy of the actor matrix becomes a call instead of vector loads, and the register
// and stack slot allocation differs.
void DominoRoot::calc_() {
    if (mHitCooldown != 0)
        --mHitCooldown;

    ksys::act::Actor* actor = mActor;
    ksys::phys::RigidBody* body = actor->getMainBody();

    sead::Vector3f hit_pos = sead::Vector3f::zero;
    sead::Vector3f velocity = sead::Vector3f::zero;
    f32 speed = 0.0f;
    bool hit_dynamic_body = false;

    if (body) {
        body->setIgnoreWater(*mIsIgnoreWater_s);

        if (auto* info = body->getContactPointInfo(); info && info->getNumContactPoints() != 0) {
            const auto end = info->end();
            if (info->begin() != end) {
                for (auto it = info->begin(); it != end; ++it) {
                    const ksys::phys::ContactPoint* point = *it;
                    auto* other_body = point->body_b;
                    if (!other_body)
                        continue;

                    hit_pos =
                        it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

                    if (other_body->getMotionType() == ksys::phys::MotionType::Fixed) {
                        if (other_body->getMotionType() == ksys::phys::MotionType::Fixed ||
                            other_body->getMotionType() == ksys::phys::MotionType::Keyframed) {
                            // The other body is static, so the contact counts as hitting the
                            // ground.
                            if (!isCurrentChild("倒れる"))
                                continue;
                            if (!*mEnableToEmitSpEffect_m)
                                continue;

                            sead::Matrix34f inv_mtx = actor->getMtx();
                            inv_mtx.invert();
                            if (mHasHitGround)
                                continue;

                            // Height of the contact point above the actor's home position, measured
                            // along the actor's local Y axis.
                            const sead::Vector3f local_y_axis{inv_mtx(1, 0), inv_mtx(1, 1),
                                                              inv_mtx(1, 2)};
                            const sead::Vector3f home_pos = actor->getHomeMtx().getTranslation();
                            if (hit_pos.dot(local_y_axis) - home_pos.dot(local_y_axis) >=
                                mCheckHeight) {
                                eft::Effect effect;
                                ksys::xlink::xlinkSearchAndEmit(
                                    ksys::reaction::ReactionMgr::instance()->getHitProc(),
                                    "DominoHitGnd", ksys::xlink::SearchType::Both, &effect);
                                effect.setPos(hit_pos);
                                mHasHitGround = true;
                            }
                        }
                    } else {
                        // The other body is dynamic, so the contact pushes it.
                        if (!isCurrentChild("待機"))
                            continue;

                        other_body->getPointVelocity(&velocity, hit_pos);
                        speed = velocity.length();
                        const f32 mass_inv = body->getMassInv();
                        const f32 mass = other_body->getMass();

                        auto* tag =
                            sead::DynamicCast<ksys::act::PhysicsUserTag>(other_body->getUserTag());
                        if (!tag)
                            continue;

                        ksys::act::ActorLinkConstDataAccess accessor;
                        tag->acquireActor(&accessor);
                        if (!accessor.hasProc())
                            continue;

                        const f32 impulse = speed * (mass_inv * mass);
                        if (impulse >= *mPointVelTh_s) {
                            if (mHitCooldown == 0) {
                                actor->setXLinkPropertyValue(4, impulse);

                                xlink2::HandleSLink handle;
                                ksys::snd::emitSLink(actor, "HitOther", &handle);

                                auto elink = ksys::eft::searchAndEmitELink(
                                    ksys::reaction::ReactionMgr::instance()->getHitProc(),
                                    "DominoHitL");
                                setEffectPos(elink, hit_pos);
                                mHitCooldown = 10;
                            }

                            hit_dynamic_body = true;
                        }
                    }
                }
            }
        }
    }

    // Check whether the actor was hit by an attack that makes it fall over.
    bool has_attack = false;
    if (!hit_dynamic_body && isCurrentChild("待機")) {
        if (uking::act::hasSensorAttackInfo(actor)) {
            const s32 num = uking::act::getNumSensorAttackInfo(actor);
            for (s32 i = 0; i < num; ++i) {
                auto* info = uking::act::getSensorAttackInfo(actor, i);
                if (!info)
                    continue;

                hit_pos = info->mPosition;
                velocity = info->mAttackVelocity;
                speed = velocity.length();
                has_attack = info->hasAttackType(0x1010);
            }
        }
    }

    // Fall over when the actor pushed a dynamic body hard enough or was hit by an attack.
    if (!isCurrentChild("待機"))
        return;
    if (!hit_dynamic_body && !has_attack)
        return;

    sead::Vector3f dir = actor->getMtx().getBase(2);
    dir.y = 0.0f;
    dir *= speed;

    if (!body)
        return;

    sead::Vector3f ang_vel = sead::Vector3f::ey.cross(dir);
    dir.normalize();
    dir *= *mLinearRate_s;

    ang_vel.normalize();
    ang_vel *= *mAngRate_s;
    sead::Vector3f inertia;
    body->getInertiaLocal(&inertia);
    ang_vel.x /= inertia.x;
    ang_vel.y /= inertia.y;
    ang_vel.z /= inertia.z;

    changeToFallOverChild(dir, ang_vel);

    ksys::snd::searchAndEmitSLink(actor, "StartFallDown", false);
    auto elink = ksys::eft::searchAndEmitELink(
        ksys::reaction::ReactionMgr::instance()->getHitProc(), "DominoRoot");

    sead::BoundBox3f aabb;
    body->getAabbInWorld(&aabb);
    setEffectPos(elink,
                 sead::Vector3f{hit_pos.x, aabb.getCenter().y - aabb.getHalfSizeY(), hit_pos.z});
}

void DominoRoot::changeToFallOverChild(const sead::Vector3f& dyn_vel,
                                       const sead::Vector3f& dyn_ang_vel) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(dyn_vel, "DynVel", -1);
    params.addVec3(dyn_ang_vel, "DynAngVel", -1);
    changeChild("倒れる", &params);
}

}  // namespace uking::ai
