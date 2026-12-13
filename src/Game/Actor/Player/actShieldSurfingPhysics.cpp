#include "Game/Actor/Player/actShieldSurfingPhysics.h"

#include <controller/seadControllerBase.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking::act {

// NON_MATCHING: the control flow, helper calls and memory accesses match the original; only
// register allocation and scheduling differ. In particular the original spills many of the
// intermediate vectors to the stack and keeps an extra begin iterator alive, which makes this
// build slightly smaller.
void ShieldSurfingPhysics::analyzeGroundContacts(GroundContactInfo* info,
                                                 ksys::act::PlayerLink* link) {
    ksys::phys::RigidBody* body = mRigidBody;

    body->getTransform(&info->mTransform);
    info->mBasisX.set(info->mTransform.m[0][0], info->mTransform.m[1][0], info->mTransform.m[2][0]);
    info->mBasisY.set(info->mTransform.m[0][1], info->mTransform.m[1][1], info->mTransform.m[2][1]);
    info->mBasisZ.set(info->mTransform.m[0][2], info->mTransform.m[1][2], info->mTransform.m[2][2]);
    info->mHasTaggedContact = false;

    bool ray_hit = false;
    bool ray_hit_shallow = false;
    {
        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setLayers(mLayerMaskBuilder);

        sead::Vector3f dir = info->mBasisZ;
        dir.y = 0.0f;
        const f32 dir_len = dir.normalize();
        if (dir_len > sead::Mathf::epsilon()) {
            sead::Vector3f position;
            body->getPosition(&position);
            position.y += 0.6f;
            query.setStartAndDisplacementScaled(position, dir, 2.0f);
            if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
                ray_hit = true;
                ray_hit_shallow = query.getHitNormal().dot(sead::Vector3f::ey) <= 0.25f;
            }
        }
    }

    info->mPlayerLink = link;
    info->mGrounded = (mFlags >> 1) & 1;

    sead::Vector3f forward = -info->mBasisZ;
    forward.y = 0.0f;
    forward.normalize();

    sead::Vector3f com;
    body->getCenterOfMassInWorld(&com);

    mStrongImpact = 0;
    mImpactNormal = sead::Vector3f::ey;

    sead::Vector3f contact_sum(0.0f, 0.0f, 0.0f);
    sead::Vector3f slope_sum(0.0f, 0.0f, 0.0f);
    bool found_steep = false;
    f32 max_vert = 0.0f;
    f32 min_vert = sead::Mathf::maxNumber();

    mCollisionInfo->lock();
    for (auto* colliding = mCollisionInfo->getCollidingBodies().front(); colliding;
         colliding = mCollisionInfo->getCollidingBodies().next(colliding)) {
        ksys::phys::RigidBody* other = colliding->bodies[0];
        if (!other)
            continue;

        ksys::phys::ContactPointInfo* contact_info = other->getContactPointInfo();
        if (!contact_info || contact_info->getNumContactPoints() == 0)
            continue;

        const auto end = contact_info->end();
        for (auto it = contact_info->begin(); it != end; ++it) {
            sead::Vector3f point;
            it.getPointPosition(&point, ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

            const ksys::phys::ContactPoint* contact = it.getPoint();
            const sead::Vector3f normal = contact->separating_normal;
            const sead::Vector3f inv_normal = -normal;

            const f32 vert = point.y - com.y;
            const f32 along = forward.dot(com - point);

            if (vert <= 0.5f) {
                if (!ray_hit_shallow || inv_normal.y > 0.25f) {
                    contact_sum -= normal;

                    ksys::phys::RigidBody* contact_body = contact->body_b;
                    if (contact_body) {
                        auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(
                            contact_body->getUserTag());
                        if (tag) {
                            ksys::act::ActorLinkConstDataAccess accessor;
                            tag->acquireActor(&accessor);
                            if (accessor.hasTag(0x8edb9511))
                                info->mHasTaggedContact = true;
                        }
                    }
                }

                if (along > 0.01f)
                    slope_sum -= normal;
            } else if (along > 0.01f && forward.dot(inv_normal) > 0.7f && inv_normal.y < 0.42f) {
                found_steep = true;
            }

            if (vert > max_vert)
                max_vert = vert;
            if (vert < min_vert) {
                min_vert = vert;
                mMaterialMask = contact->material_mask_b;
            }
        }
    }
    mCollisionInfo->unlock();

    mMaxContactHeight = max_vert;

    if (found_steep) {
        const sead::Vector3f basis_y(info->mTransform.m[0][1], info->mTransform.m[1][1],
                                     info->mTransform.m[2][1]);

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, 0.3f,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);

        sead::Vector3f cast_dir = info->mBasisZ;
        cast_dir.y = 0.0f;
        const f32 cast_dir_len = cast_dir.normalize();

        f32 max_impulse = 0.0f;
        bool any_impact = false;
        if (cast_dir_len > sead::Mathf::epsilon()) {
            for (int i = 0; i != 2; ++i) {
                const f32 scale = i == 0 ? 0.9f : 1.4f;
                const sead::Vector3f start = com + basis_y * scale;
                const sead::Vector3f end = start + cast_dir * 0.75f;

                cast.setStartAndEnd(start, end);
                ksys::phys::ShapeCast& shape_cast = cast;
                if (!shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes))
                    continue;

                auto* cast_info = cast.getContactPointInfo();
                const auto cast_end = cast_info->end();
                for (auto it = cast_info->begin(); it != cast_end; ++it) {
                    sead::Vector3f point;
                    it.getPointPosition(&point,
                                        ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

                    const ksys::phys::ContactPoint* contact = it.getPoint();
                    const sead::Vector3f normal = contact->separating_normal;

                    sead::Vector3f velocity;
                    contact->body_b->getPointVelocity(&velocity, point);

                    const f32 impact = (velocity - mVelocity).dot(normal);
                    if (impact < 0.0f) {
                        const f32 mass = mCharacterController->getMass();
                        const f32 impulse = sead::Mathf::abs(impact * mass);
                        if (impulse > max_impulse) {
                            mImpactNormal = -normal;
                            max_impulse = impulse;
                        }
                        any_impact = true;
                    }
                }
                info->mImpulse = max_impulse;
            }

            if (info->mImpulse > 500.0f && any_impact)
                mStrongImpact = 1;
        }
    }

    bool found_steep_slope = false;
    bool set_grounded = false;
    if (contact_sum != sead::Vector3f::zero) {
        const f32 contact_len = contact_sum.normalize();
        if (contact_len > sead::Mathf::epsilon()) {
            const sead::Vector3f up_cross = contact_sum.cross(sead::Vector3f::ey);
            const f32 ground_angle =
                sead::Mathf::atan2(up_cross.length(), contact_sum.dot(sead::Vector3f::ey));
            mGroundNormal = contact_sum;

            if (slope_sum != sead::Vector3f::zero) {
                const f32 slope_len = slope_sum.normalize();
                if (slope_len > sead::Mathf::epsilon()) {
                    sead::Vector3f basis_x = info->mBasisX;
                    basis_x.y = 0.0f;
                    basis_x.normalize();

                    sead::Vector3f perp = slope_sum - basis_x * slope_sum.dot(basis_x);
                    perp.normalize();

                    const sead::Vector3f perp_cross = perp.cross(forward);
                    const f32 slope_angle =
                        sead::Mathf::atan2(perp_cross.length(), perp.dot(forward));

                    if (sead::Mathf::rad2deg(slope_angle) < 70.0f) {
                        ksys::phys::SphereCast cast(
                            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player,
                            nullptr, 0x80, ksys::phys::ShapeCast::Mode::ClosestHit,
                            sead::Vector3f::zero, 0.5f, sead::SafeString::cEmptyString,
                            ksys::phys::LowPriority::No);
                        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);

                        sead::Vector3f start = com;
                        start.y += 0.3f;
                        cast.setStartAndDisplacementScaled(start, -forward, 0.2f);

                        ksys::phys::ShapeCast& shape_cast = cast;
                        if (shape_cast.executeQuery(
                                ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                            auto* cast_info = cast.getContactPointInfo();
                            const auto end = cast_info->end();
                            auto it = cast_info->begin();
                            if (it != end) {
                                f32 max_dot = -1.0f;
                                f32 min_dot = 1.0f;
                                sead::Vector3f max_normal(0.0f, 0.0f, 0.0f);
                                sead::Vector3f min_normal(0.0f, 0.0f, 0.0f);
                                bool has_max = false;
                                bool has_min = false;
                                do {
                                    const ksys::phys::ContactPoint* contact = it.getPoint();
                                    const sead::Vector3f normal = -contact->separating_normal;
                                    const f32 dot = forward.dot(normal);
                                    if (dot >= max_dot) {
                                        has_max = true;
                                        max_normal = normal;
                                        max_dot = dot;
                                    }
                                    if (dot <= min_dot) {
                                        has_min = true;
                                        min_normal = normal;
                                        min_dot = dot;
                                    }
                                    ++it;
                                } while (it != end);

                                if (has_max && has_min) {
                                    const sead::Vector3f normal_cross =
                                        max_normal.cross(min_normal);
                                    const f32 normal_angle = sead::Mathf::atan2(
                                        normal_cross.length(), max_normal.dot(min_normal));
                                    if (sead::Mathf::rad2deg(normal_angle) >= 45.0f) {
                                        slope_sum += mGroundNormal;
                                        mSteepGroundNormal = slope_sum;
                                        mSteepGroundNormal.normalize();
                                        found_steep_slope = true;
                                    }
                                }
                            }
                        }

                        found_steep_slope &= !(ray_hit || found_steep);
                    }
                }
            }

            set_grounded = sead::Mathf::rad2deg(ground_angle) <= 75.0f;
        }
    }

    mFlags = set_grounded ? (mFlags | 2) : (mFlags & ~2);
    mFlags = found_steep ? (mFlags | 4) : (mFlags & ~4);
    mFlags = found_steep_slope ? (mFlags | 0x20) : (mFlags & ~0x20);

    sead::ControllerBase* controller = link->getControllerBaseMaybe();
    info->mAnalogTriggers2.x = controller->getLeftAnalogTrigger();
    info->mAnalogTriggers2.y = controller->getRightAnalogTrigger();
    info->mAnalogTriggers.x = controller->getLeftAnalogTrigger();
    info->mAnalogTriggers.y = controller->getRightAnalogTrigger();
}

}  // namespace uking::act
