#include "Game/Actor/Player/actPlayerClimbPhysics.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physClosestPointQueryWithInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking::act {

PlayerClimbPhysics::WallContact PlayerClimbPhysics::sWallContacts[48];

namespace {

/// Probe offsets along the body's up axis that are used to search for climbable walls.
const f32 cProbeOffsets[4] = {1.25f, 0.875f, 0.5f, 0.5f};

constexpr f32 cSphereRadius = 0.35f;
/// Cosine of the largest wall slope that can still be climbed.
constexpr f32 cMaxWallSlopeCos = 0.8f;
constexpr f32 cMinCastLength = 0.1f;
constexpr f32 cLongQueryOffset = 0.05f;
constexpr f32 cShortQueryOffset = 0.01f;
constexpr f32 cSmoothRate = 0.05f;
constexpr f32 cForceSmoothRate = 0.2f;
constexpr f32 cMinLedgeAngleDeg = 45.0f;
constexpr f32 cRadToDeg = 57.295776f;
/// Tag that identifies actors whose velocity should be added to the climb velocity.
constexpr u32 cWaterClimbTag = 0xf50873bc;

}  // namespace

// NON_MATCHING: register allocation and stack frame layout differ from the original
// (the more idiomatic Vector3f locals are loaded as pairs instead of separate scalars).
// The control flow, the call sequence and the constants are otherwise identical.
ksys::phys::RigidBody* PlayerClimbPhysics::calcClimbWallContacts(const sead::Matrix34f& mtx,
                                                                 const sead::Vector3f& dir,
                                                                 bool check_ledge, bool long_step) {
    mFlags &= ~(u32(1) << 2 | u32(1) << 3 | u32(1) << 5 | u32(1) << 6 | u32(1) << 22);

    const sead::Vector3f mtx_col0{mtx.m[0][0], mtx.m[1][0], mtx.m[2][0]};
    const sead::Vector3f mtx_col1{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    const sead::Vector3f mtx_col2{mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]};
    const sead::Vector3f mtx_trans{mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]};

    sead::FixedPtrArray<WallContact, 48> wall_contacts[3];

    sead::Vector3f cast_dir = dir;
    shapeCastClimbCheckBodies(&cast_dir, mtx, dir);

    sead::Vector3f cast_dir_n = cast_dir;
    const f32 cast_length = cast_dir_n.normalize();

    sead::Vector3f dir_h{cast_dir.x, 0.0f, cast_dir.z};
    dir_h.normalize();

    bool is_climb_state = false;
    if (mState == 3)
        is_climb_state = dir_h.dot(sead::Vector3f::ey) < cMaxWallSlopeCos;

    const sead::Vector3f neg_col2 = -mtx_col2;
    const sead::Vector3f base = mtx_trans + cast_dir;

    int contact_index = 0;
    int num_stored = 0;
    bool prefer_water = false;

    const f32 query_offset = (cast_length < cMinCastLength && long_step && mState == 2) ?
                                 cLongQueryOffset :
                                 cShortQueryOffset;

    for (int i = 0; i < 4; ++i) {
        // The fourth probe is only used when the previous probes found nothing.
        if (i == 3 && (prefer_water || num_stored > 0))
            break;

        const int group = i < 3 ? i : 2;
        const f32 offset = cProbeOffsets[i];

        sead::Vector3f start = base + mtx_col1 * offset;
        sead::Vector3f disp = mtx_col2;
        f32 scale = (mFlags & 1) ? mRadiusScale : 0.5f;

        if (i == 1) {
            disp = mtx_col2 + cast_dir_n;
            disp.normalize();
        } else if (i == 3) {
            disp = mtx_col2 - cast_dir_n;
            disp.normalize();
            scale = cast_length + scale;
        }

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::_1, sead::Vector3f::zero, cSphereRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndDisplacementScaled(start, disp, scale);
        cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);

        if (!cast.hasHit())
            continue;

        const sead::Vector3f hit_pos = cast.getContactPointInfo()->begin().getHitPosition(cast);
        const sead::Vector3f sphere_pos = hit_pos + disp * query_offset;

        ksys::phys::SphereBasedClosestPointQuery query(
            sphere_pos, cSphereRadius, ksys::phys::ContactLayer::EntityPlayer,
            ksys::phys::GroundHit::Player, nullptr, 0x80, sead::SafeString::cEmptyString, 0,
            ksys::phys::LowPriority::No);
        query.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);
        query.execute(1);

        if (!query.isSuccess())
            continue;

        ksys::phys::ContactPointInfo* info = query.getContactPointInfo();
        const auto end = info->end();
        auto it = info->begin();
        while (it != end) {
            auto* point = it.getPoint();

            const auto wall_code = point->material_mask_b.getWallCode();
            const auto floor_code = point->material_mask_b.getFloorCode();
            const bool climbable = wall_code != ksys::phys::WallCode::NoClimb &&
                                   wall_code != ksys::phys::WallCode::NoDashUpAndNoClimb &&
                                   wall_code != ksys::phys::WallCode::LadderSide &&
                                   wall_code != ksys::phys::WallCode::Slip &&
                                   floor_code != ksys::phys::FloorCode::Slip;

            bool done = false;
            if (climbable) {
                if (contact_index > 0x2f) {
                    done = true;
                } else {
                    sead::Vector3f point_pos;
                    it.getPointPosition(&point_pos,
                                        ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                    const sead::Vector3f normal = point->separating_normal;

                    sead::Vector3f delta = point_pos - start;
                    bool accepted = true;
                    if (delta.dot(mtx_col2) < 0.0f) {
                        delta -= mtx_col1 * delta.dot(mtx_col1);
                        const f32 len = delta.normalize();
                        if (len > 0.0f) {
                            sead::Vector3f cross;
                            cross.setCross(delta, neg_col2);
                            const f32 angle =
                                sead::Mathf::atan2(cross.length(), delta.dot(neg_col2));
                            if (angle * cRadToDeg < cMinLedgeAngleDeg)
                                accepted = false;
                        }
                    }

                    if (accepted && ((mFlags & 1) == 0 || mtx_col2.dot(-normal) <= 0.0f)) {
                        const auto layer = point->body_b->getContactLayer();
                        u32 material = point->material_mask_b.getRawData();
                        // MaterialMaskData custom flag at bit 27 (water).
                        if ((material >> 27) & 1) {
                            mFlags |= 0x2000000;
                            mTouchingWater = true;
                            material = point->material_mask_b.getRawData();
                        }
                        if ((material & 0x7c00) == 0x1800)  // FloorCode::NarrowPlace
                            mFlags |= 0x4000000;
                        if ((material & 0xf8000) == 0x48000)  // WallCode::IceMakerBlock
                            mFlags |= 0x8000000;

                        auto& contact = sWallContacts[contact_index];
                        contact.type = 2;
                        contact.position = point_pos;
                        contact.normal = -normal;
                        contact.body = point->body_b;
                        // WallCode::NoSlipRain
                        if ((point->material_mask_b.getRawData() & 0xf8000) == 0x38000)
                            mFlags |= 0x100000;

                        prefer_water |=
                            is_climb_state && layer == ksys::phys::ContactLayer::EntityTree;

                        if (!wall_contacts[group].isFull())
                            wall_contacts[group].pushBack(&contact);

                        ++num_stored;
                    }
                }
            }

            if (done)
                break;

            // Skip over contact points that are marked as invalid.
            do {
                ++it;
            } while (it != end &&
                     it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
            ++contact_index;
        }
    }

    // If no wall was found, search for one with a ray cast along the body's up axis.
    if (!is_climb_state && num_stored == 0) {
        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.enableLayer(ksys::phys::ContactLayer::EntityTree);

        const sead::Vector3f start = mtx_trans + mtx_col1 * cSphereRadius;
        sead::Vector3f disp = mtx_col2 - cast_dir_n * 2.0f;
        disp.normalize();

        query.setStartAndDisplacementScaled(start, disp, cast_length * 2.0f + 2.0f + cSphereRadius);

        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            auto* hit_body = query.getHitRigidBody();
            if (hit_body != nullptr &&
                hit_body->getMotionType() != ksys::phys::MotionType::Dynamic) {
                const auto wall_code = query.getMaterialMask().getWallCode();
                const auto floor_code = query.getMaterialMask().getFloorCode();
                if (wall_code != ksys::phys::WallCode::NoClimb &&
                    wall_code != ksys::phys::WallCode::NoDashUpAndNoClimb &&
                    wall_code != ksys::phys::WallCode::LadderSide &&
                    wall_code != ksys::phys::WallCode::Slip &&
                    floor_code != ksys::phys::FloorCode::Slip) {
                    auto& contact = sWallContacts[contact_index];
                    query.getHitNormal(&contact.normal);
                    query.getHitPosition(&contact.position);
                    contact.type = 1;
                    contact.body = hit_body;
                    if (!wall_contacts[2].isFull())
                        wall_contacts[2].pushBack(&contact);
                }
            }
        }
    }

    // Average the contacts that were found and remember the body we are climbing on.
    sead::Vector3f sum_normal[3] = {sead::Vector3f::zero, sead::Vector3f::zero,
                                    sead::Vector3f::zero};
    sead::Vector3f sum_position[3] = {sead::Vector3f::zero, sead::Vector3f::zero,
                                      sead::Vector3f::zero};
    ksys::phys::RigidBody* climb_body = nullptr;
    bool has_contacts = false;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < wall_contacts[i].size(); ++j) {
            auto* contact = wall_contacts[i][j];
            if ((mFlags & 1) != 0) {
                climb_body = contact->body;
            } else if (climb_body == nullptr || !mController->isWaterClimbEnabled() ||
                       !contact->body->isWaterCollisionEnabled()) {
                climb_body = contact->body;
            }
            sum_normal[i] += contact->normal;
            sum_position[i] += contact->position;
        }
        if (wall_contacts[i].size() > 0)
            has_contacts = true;
    }

    // Combine the per-group sums: groups with more than one contact are averaged first.
    sead::Vector3f avg_normal = sead::Vector3f::zero;
    sead::Vector3f avg_position = sead::Vector3f::zero;
    int num_groups = 0;
    for (int i = 0; i < 3; ++i) {
        if (wall_contacts[i].size() <= 0)
            continue;

        ++num_groups;
        sead::Vector3f group_normal = sum_normal[i];
        sead::Vector3f group_position = sum_position[i];
        if (wall_contacts[i].size() != 1) {
            group_normal.normalize();
            group_position *= 1.0f / static_cast<f32>(wall_contacts[i].size());
        }
        avg_normal += group_normal;
        avg_position += group_position;
    }

    if (num_groups > 1) {
        avg_normal.normalize();
        avg_position *= 1.0f / static_cast<f32>(num_groups);
    }

    sead::Vector3f pos = mtx_trans;

    if (has_contacts) {
        if ((mFlags & 1) == 0) {
            const f32 blend = prefer_water ? cSmoothRate : cForceSmoothRate;
            mClimbPoint += (avg_position - mClimbPoint) * cForceSmoothRate;
            mWallNormal += (avg_normal - mWallNormal) * blend;
        } else {
            mClimbPoint = avg_position;
            mWallNormal = avg_normal;
        }

        // Add the velocity of the body we are standing on if it is tagged as climbable.
        if (climb_body != nullptr) {
            if (auto* tag =
                    sead::DynamicCast<ksys::act::PhysicsUserTag>(climb_body->getUserTag())) {
                ksys::act::ActorLinkConstDataAccess accessor;
                tag->acquireActor(&accessor);
                if (accessor.hasTag(cWaterClimbTag)) {
                    sead::Vector3f velocity;
                    climb_body->getLinearVelocity(&velocity);
                    const f32 speed = velocity.dot(mtx_col2);
                    const f32 factor = ksys::phys::System::instance()->get64();
                    mClimbPoint += mtx_col2 * speed * factor * 0.8f;
                }
            }
        }

        // Convert the climb velocity to the body's local space.
        sead::Matrix34f climb_mtx = mtx;
        climb_mtx.m[0][3] += cast_dir.x;
        climb_mtx.m[1][3] += cast_dir.y;
        climb_mtx.m[2][3] += cast_dir.z;
        pos += cast_dir;

        sead::Matrix34f inv;
        sead::Matrix34CalcCommon<float>::inverse(inv, climb_mtx);
        mClimbPointLocal = inv * mClimbPoint;
        mClimbPointLocal.z = 0.0f;
    }

    checkClimbLedge(pos, mtx_col0, mtx_col1, mtx_col2, check_ledge);
    findLowestClimbContact(pos, mtx_col0, mtx_col1, mtx_col2);

    if (climb_body == nullptr) {
        mGroundBody = nullptr;
    } else {
        climb_body->getPointVelocity(&mCastPoint, mClimbPoint);
        mGroundBody = climb_body;
        if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(climb_body->getUserTag())) {
            ksys::act::ActorLinkConstDataAccess accessor;
            tag->acquireActor(&accessor);
            const bool acquired = accessor.linkAcquire(&mLink);
            if (acquired)
                return climb_body;
        }
    }

    mLink.reset();
    return climb_body;
}

}  // namespace uking::act
