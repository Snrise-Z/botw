#include "Game/Actor/Player/actPlayerClimbPhysics.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Constraint/physFixedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physClosestPointQueryWithInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/System/physUtil.h"

namespace uking::act {

PlayerClimbPhysics::WallContact PlayerClimbPhysics::sWallContacts[48];

namespace {

/// Probe offsets along the body's up axis that are used to search for climbable walls.
const f32 cProbeOffsets[4] = {1.25f, 0.875f, 0.5f, 0.5f};

constexpr f32 cSphereRadius = 0.35f;
/// Sphere radius used for the downward probes towards a wall.
constexpr f32 cGroundCastRadius = 0.24f;
/// Reduced sphere radius used when the probe only hits non-climbable walls.
constexpr f32 cSmallCastRadius = 0.1f;
/// Cosine of the largest wall slope that can still be climbed.
constexpr f32 cMaxWallSlopeCos = 0.8f;
constexpr f32 cMinCastLength = 0.1f;
constexpr f32 cLongQueryOffset = 0.05f;
constexpr f32 cShortQueryOffset = 0.01f;
constexpr f32 cSmoothRate = 0.05f;
constexpr f32 cForceSmoothRate = 0.2f;
constexpr f32 cMinLedgeAngleDeg = 45.0f;
constexpr f32 cRadToDeg = 57.295776f;
/// Vertical offset of the upper probe used to search for climbable walls.
constexpr f32 cUpperProbeOffset = 0.9f;
/// Extra horizontal reach allowed when matching a contact against the previous climb point.
constexpr f32 cContactDistanceMargin = 0.2f;
/// Smallest upward component a ledge top normal must have to be considered a ledge.
constexpr f32 cLedgeTopNormalY = 0.6f;
/// Tag that identifies actors whose velocity should be added to the climb velocity.
constexpr u32 cWaterClimbTag = 0xf50873bc;
/// Sphere radius used by the probes that look for the lowest climb contact.
constexpr f32 cLowestContactRadius = 0.2f;
/// Angle by which the ledge probe shape is tilted, in degrees.
constexpr f32 cLedgeProbeAngleDeg = 50.0f;
/// Vertical offset of the ledge probe shape's start position.
constexpr f32 cLedgeProbeStartOffset = 0.4f;
/// Length of the ledge probe cast.
constexpr f32 cLedgeProbeLength = 1.5f;
/// Distance along the body's up axis at which the ledge top is expected.
constexpr f32 cLedgeTopUpOffset = 1.4f;
/// Smallest tilt, in degrees, at which the ground below the player is still checked.
constexpr f32 cGroundBelowMinTiltDeg = 30.0f;
/// Distance below the climb body that the ground check reaches.
constexpr f32 cGroundBelowReach = 0.2f;
/// Factor applied to the body's up axis to offset the two probes that look for the wall normal
/// at the start of a climb.
constexpr f32 cStartWallProbeUpStep = 0.3f;
/// Smallest angle, in degrees, between a contact normal and the up axis for the contact to count
/// as a wall rather than a floor.
constexpr f32 cStartWallMinAngleDeg = 20.0f;
/// Largest alignment, after negation, between the wall normal found by the second probe and the
/// probing direction.
constexpr f32 cStartWallNormalDot = 0.5f;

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
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, cSphereRadius,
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
                    const f32 factor = ksys::phys::System::instance()->getDeltaTime();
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

// NON_MATCHING: the original keeps many more values live across the contact probe loop, so its
// stack frame is larger and a couple of the normalized-vector computations are duplicated. It also
// evaluates and discards dir.length() before the probe loop, which accounts for part of the frame
// and size difference. The call sequence, control flow, constants and field updates are otherwise
// identical; note that the non-climbable scan pass deliberately advances contact_index too,
// sharing the sWallContacts budget with the recording pass exactly like the original.
ksys::phys::RigidBody*
PlayerClimbPhysics::calcGroundDownToWallCheck(sead::Matrix34f& mtx,
                                              const sead::Matrix34f& ground_mtx,
                                              const sead::Vector3f& dir, bool force) {
    mFlags &= ~(u32(1) << 5 | u32(1) << 6);

    // Set up the horizontal reference direction used by the downward probes when the player is
    // climbing down from a slope towards a wall.
    if (mGroundDownRefInitialized == 0) {
        const sead::Vector3f delta = mtx.getTranslation() - mGroundDownBasePos;
        if (delta.dot(mGroundDownBaseNormal) <= 0.0f) {
            sead::Vector3f dir_xz{mGroundDownBasePos.x - mtx.m[0][3], 0.0f,
                                  mGroundDownBasePos.z - mtx.m[2][3]};
            const f32 length = dir_xz.normalize();
            if (length > sead::Mathf::epsilon() && dir_xz.dot(mGroundDownWallDir) > 0.5f) {
                mGroundDownWallDir = dir_xz;
                mGroundDownProbeDir = -dir_xz;
            }
        } else {
            mGroundDownProbeDir = -mGroundDownWallNormal;
            mGroundDownRefInitialized = 1;
            mGroundDownWallDir = mGroundDownWallNormal;
        }
    }

    const sead::Vector3f col1{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    const sead::Vector3f trans{mtx.m[0][3], dir.y > 0.0f ? ground_mtx.m[1][3] : mtx.m[1][3],
                               mtx.m[2][3]};
    const sead::Vector3f base = trans + col1 * cLongQueryOffset;

    // How far along the up axis the first probe is offset from the climb point.
    f32 up_offset = 1.0f;
    if (mGroundDownRefInitialized == 1 && ground_mtx.m[1][3] - mGroundDownBasePos.y < -0.1f)
        up_offset = 0.5f;

    sead::FixedPtrArray<WallContact, 48> wall_contacts;

    f32 radius = cGroundCastRadius;
    bool radius_reduced = false;
    bool found_low_contact = false;
    int contact_index = 0;

    for (int i = 0; i < 5; ++i) {
        sead::Vector3f start;
        sead::Vector3f disp;
        f32 scale;
        // The last probe is only a fallback and does not use the "already climbed" handling.
        const bool check_wall_codes = i != 4;
        const bool lower_probe = i >= 1 && i <= 3;

        if (i == 4) {
            if ((mFlags & 1) != 0 || wall_contacts.size() > 0)
                break;
            start = base;
            disp = mClimbPoint - base;
            disp.normalize();
            scale = 2.0f;
        } else if (i == 0) {
            start = base;
            disp = mGroundDownProbeDir - sead::Vector3f::ey * up_offset;
            disp.normalize();
            scale = 2.0f;
        } else {
            // Probes 1..3 are only used when moving downwards.
            if (dir.y > 0.0f)
                continue;
            start = trans + col1 * cProbeOffsets[i - 1];
            disp = mGroundDownProbeDir;
            scale = start.y < mGroundDownBasePos.y + 0.1f ? 1.0f : 0.5f;
        }

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, radius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndDisplacementScaled(start, disp, scale);
        ksys::phys::ShapeCast& shape_cast = cast;
        shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No);

        // If the cast still hits a wall that cannot be climbed, retry with a smaller sphere so
        // that the contact is found closer to the surface. This pass consumes entries of the
        // shared contact pool just like the recording pass below.
        if (!radius_reduced && cast.hasHit()) {
            bool found = false;
            auto info = cast.getContactPointInfo();
            for (auto it = info->begin(), end = info->end(); it != end;) {
                const auto wall_code = it.getPoint()->material_mask_b.getWallCode();
                if (wall_code == ksys::phys::WallCode::NoClimb ||
                    wall_code == ksys::phys::WallCode::NoDashUpAndNoClimb)
                    found = true;

                do {
                    ++it;
                } while (it != end &&
                         it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
                ++contact_index;
            }

            if (found) {
                radius_reduced = true;
                radius = cSmallCastRadius;
                cast.setRadius(cSmallCastRadius);
                ksys::phys::ShapeCast& shape_cast = cast;
                shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No);
            }
        }

        if (!cast.hasHit())
            continue;

        // Record the contacts of this cast.
        auto info = cast.getContactPointInfo();
        auto it = info->begin();
        auto end = info->end();

        while (contact_index <= 0x2f && it != end) {
            const auto* point = it.getPoint();

            bool record = false;
            sead::Vector3f position;
            sead::Vector3f normal;

            const auto wall_code = point->material_mask_b.getWallCode();
            if (i == 0 || !(wall_code == ksys::phys::WallCode::NoClimb ||
                            wall_code == ksys::phys::WallCode::NoDashUpAndNoClimb)) {
                // A non-climbable wall found by the first probe means later probes have to use
                // the smaller sphere radius.
                if (wall_code == ksys::phys::WallCode::NoClimb ||
                    wall_code == ksys::phys::WallCode::NoDashUpAndNoClimb)
                    radius_reduced = true;

                it.getPointPosition(&position,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                normal = -point->separating_normal;

                const f32 dy = mGroundDownContactPos.y - position.y;
                if (i == 0) {
                    if (dy <= 0.5f || normal.dot(sead::Vector3f::ey) <= 0.7f) {
                        // When the surface is almost horizontal, treat the contact as ground.
                        if (mGroundDownRefInitialized == 0) {
                            if ((position - mGroundDownContactPos).dot(mGroundDownWallNormal) >=
                                0.0f) {
                                if (normal.dot(sead::Vector3f::ey) < 0.93f)
                                    normal = sead::Vector3f::ey;
                            } else {
                                normal = sead::Vector3f::ey;
                            }
                        }
                        record = true;
                    }
                } else if (!(check_wall_codes && dy < 0.5f)) {
                    record = true;
                }
            }

            if (record) {
                auto& contact = sWallContacts[contact_index];
                contact.type = 2;
                contact.position = position;
                contact.normal = normal;
                contact.body = point->body_b;
                found_low_contact |= lower_probe;
                if (!wall_contacts.isFull())
                    wall_contacts.pushBack(&contact);
            }

            do {
                ++it;
            } while (it != end &&
                     it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
            ++contact_index;
        }
    }

    ksys::phys::RigidBody* climb_body = nullptr;

    if (wall_contacts.size() >= 1) {
        sead::Vector3f sum_normal = sead::Vector3f::zero;
        sead::Vector3f sum_position = sead::Vector3f::zero;
        for (int i = 0; i < wall_contacts.size(); ++i) {
            const auto* contact = wall_contacts[i];
            sum_normal += contact->normal;
            sum_position += contact->position;
        }
        climb_body = wall_contacts[wall_contacts.size() - 1]->body;

        if (wall_contacts.size() > 1) {
            sum_normal.normalize();
            sum_position *= 1.0f / static_cast<f32>(wall_contacts.size());
        }

        const f32 normal_xz =
            sead::Mathf::sqrt(sum_normal.x * sum_normal.x + sum_normal.z * sum_normal.z);
        sead::Vector3f wall_normal{normal_xz * mGroundDownWallDir.x, sum_normal.y,
                                   normal_xz * mGroundDownWallDir.z};
        wall_normal.normalize();
        mWallNormal = wall_normal;
        mClimbPoint = sum_position;

        if (!radius_reduced && found_low_contact) {
            const f32 wall_normal_xz =
                sead::Mathf::sqrt(mWallNormal.x * mWallNormal.x + mWallNormal.z * mWallNormal.z);
            if (wall_normal_xz >= sead::Mathf::epsilon()) {
                mGroundDownProbeDir.x = -mWallNormal.x;
                mGroundDownProbeDir.y = -0.0f;
                mGroundDownProbeDir.z = -mWallNormal.z;
            }
        }

        if (climb_body != nullptr) {
            const sead::Vector3f delta = mtx.getTranslation() - mClimbPoint;
            const f32 along_normal = delta.dot(mWallNormal);
            f32 offset_y = delta.y - mWallNormal.y * along_normal;
            if (dir.y < 0.0f) {
                const f32 limit = dir.y * cLongQueryOffset;
                if (limit < offset_y)
                    offset_y = limit;
            }

            const f32 along_up = delta.dot(col1);
            const sead::Vector3f perpendicular = delta - col1 * along_up;
            const f32 push = sead::Mathf::clamp(perpendicular.length() / cSphereRadius, 0.0f, 1.0f);

            mtx.m[0][3] = (delta.x - mWallNormal.x * along_normal) + mClimbPoint.x +
                          push * mWallNormal.x * cSphereRadius;
            mtx.m[1][3] = offset_y + mClimbPoint.y + push * mWallNormal.y * cSphereRadius;
            mtx.m[2][3] = (delta.z - mWallNormal.z * along_normal) + mClimbPoint.z +
                          push * mWallNormal.z * cSphereRadius;

            // Align the body's up axis with the wall so the player faces the wall while climbing.
            if (found_low_contact || force) {
                sead::Vector3f axis{mWallNormal.x, 0.0f, -mWallNormal.z};
                axis.normalize();

                sead::Vector3f target;
                target.x = axis.x * -mWallNormal.y - axis.y * -mWallNormal.z;
                target.y = axis.z * -mWallNormal.z - axis.x * -mWallNormal.x;
                target.z = axis.y * -mWallNormal.x - axis.z * -mWallNormal.y;
                target.normalize();

                const sead::Vector3f up{ground_mtx.m[0][1], ground_mtx.m[1][1], ground_mtx.m[2][1]};
                sead::Quatf rotation;
                rotation.makeVectorRotation(up, up + (target - up) * 0.4f);

                sead::Matrix34f rotation_mtx;
                rotation_mtx.fromQuat(rotation);

                const sead::Vector3f translation = mtx.getTranslation();
                mtx.m[0][3] = 0.0f;
                mtx.m[1][3] = 0.0f;
                mtx.m[2][3] = 0.0f;
                mtx.setMul(rotation_mtx, mtx);
                mtx.m[0][3] = translation.x;
                mtx.m[1][3] = translation.y;
                mtx.m[2][3] = translation.z;
            }

            sead::Matrix34f inv;
            sead::Matrix34CalcCommon<float>::inverse(inv, mtx);
            mClimbPointLocal = inv * mClimbPoint;
        }
    }

    return climb_body;
}

// NON_MATCHING: codegen-only differences. The original emits a discarded dir.length() (a square
// root with its error-check branch) before the probe loop, while clang's optimiser drops it here.
// Register allocation and the stack frame layout differ as well. The control flow, call sequence,
// constants and field updates are identical.
ksys::phys::RigidBody* PlayerClimbPhysics::calcClimbContactAndLedgeTop(sead::Matrix34f& mtx,
                                                                       const sead::Vector3f& dir) {
    mFlags &= ~(u32(1) << 5 | u32(1) << 6);
    mFlags |= (mFlags & (u32(1) << 12)) << 3;
    mFlags |= (mFlags & (u32(1) << 13)) << 3;

    sead::FixedPtrArray<WallContact, 48> wall_contacts;

    const sead::Vector3f mtx_col1{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    const sead::Vector3f mtx_col2{mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]};
    const sead::Vector3f trans{mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]};

    // The original computes the length of the climb direction here and never uses it; kept for
    // fidelity (the optimiser drops it again).
    dir.length();

    const sead::Vector3f ref_delta{mLedgeTopPos.x - trans.x, 0.0f, mLedgeTopPos.z - trans.z};
    const f32 max_contact_distance = ref_delta.length() + cContactDistanceMargin;

    ksys::phys::RigidBody* climb_body = nullptr;
    int contact_index = 0;
    bool has_contacts = false;

    for (int i = 0; i < 2; ++i) {
        const f32 up_offset = (i == 0) ? cUpperProbeOffset : cSphereRadius;
        const sead::Vector3f start = trans + mtx_col1 * up_offset;

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, cSphereRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndDisplacementScaled(start, mtx_col2, 1.0f);
        ksys::phys::ShapeCast& shape_cast = cast;
        shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No);

        if (!cast.hasHit())
            continue;

        ksys::phys::QueryContactPointInfo* info = cast.getContactPointInfo();
        const auto end = info->end();
        for (auto it = info->begin(); it != end;) {
            const auto* point = it.getPoint();
            const auto wall_code = point->material_mask_b.getWallCode();
            if (wall_code != ksys::phys::WallCode::NoClimb &&
                wall_code != ksys::phys::WallCode::NoDashUpAndNoClimb) {
                if (contact_index > 0x2f)
                    break;

                sead::Vector3f position;
                it.getPointPosition(&position,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

                const sead::Vector3f horizontal{position.x - trans.x, 0.0f, position.z - trans.z};
                if (horizontal.length() < max_contact_distance || (mFlags & 0x40000) != 0) {
                    auto& contact = sWallContacts[contact_index];
                    contact.type = 2;
                    contact.position = position;
                    contact.normal = -point->separating_normal;
                    contact.body = point->body_b;
                    if (!wall_contacts.isFull())
                        wall_contacts.pushBack(&contact);
                    if (wall_code == ksys::phys::WallCode::IceMakerBlock)
                        mFlags |= 0x8000000;
                }
            }

            do {
                ++it;
            } while (it != end &&
                     it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
            ++contact_index;
        }
    }

    if (wall_contacts.size() >= 1) {
        sead::Vector3f sum_normal = sead::Vector3f::zero;
        sead::Vector3f sum_position = sead::Vector3f::zero;
        for (int i = 0; i < wall_contacts.size(); ++i) {
            const auto* contact = wall_contacts[i];
            sum_normal += contact->normal;
            sum_position += contact->position;
        }
        climb_body = wall_contacts[wall_contacts.size() - 1]->body;

        if (wall_contacts.size() > 1) {
            sum_normal.normalize();
            sum_position *= 1.0f / static_cast<f32>(wall_contacts.size());
        }

        mWallNormal = sum_normal;
        mClimbPoint = sum_position;
        has_contacts = true;

        if ((mFlags & 0x18000) == 0) {
            const sead::Vector3f delta = trans - mClimbPoint;
            const f32 along = delta.dot(mWallNormal);
            sead::Vector3f proj = mWallNormal * along;
            if (proj.length() > cSphereRadius) {
                sead::Vector3f horizontal_normal{mWallNormal.x, 0.0f, mWallNormal.z};
                horizontal_normal.normalize();
                const f32 along_h = delta.dot(horizontal_normal);
                proj = horizontal_normal * along_h;
                if (proj.length() > cSphereRadius) {
                    mtx.m[0][3] = delta.x - proj.x + mClimbPoint.x + proj.x * cSphereRadius;
                    mtx.m[1][3] = delta.y - proj.y + mClimbPoint.y + proj.y * cSphereRadius;
                    mtx.m[2][3] = delta.z - proj.z + mClimbPoint.z + proj.z * cSphereRadius;
                }
            }
        }
    }

    wall_contacts.clear();

    sead::Vector3f avg_normal = sead::Vector3f::zero;
    sead::Vector3f avg_position = sead::Vector3f::zero;
    int contact_index2 = 0;
    bool found = false;

    for (int i = 0; i < 2 && !found; ++i) {
        const sead::Vector3f cur_trans{mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]};
        const sead::Vector3f start = cur_trans + mtx_col1 * cSphereRadius;

        sead::Vector3f disp;
        f32 scale;
        if (i == 0) {
            disp = -mtx_col1;
            scale = 1.0f;
        } else {
            disp = mtx_col2 - mtx_col1;
            disp.normalize();
            scale = 2.0f;
        }

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, cSphereRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndDisplacementScaled(start, disp, scale);
        ksys::phys::ShapeCast& shape_cast = cast;
        shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No);

        if (!cast.hasHit())
            continue;

        ksys::phys::QueryContactPointInfo* info = cast.getContactPointInfo();
        const auto end = info->end();
        for (auto it = info->begin(); it != end;) {
            const auto* point = it.getPoint();
            const auto wall_code = point->material_mask_b.getWallCode();
            if (wall_code != ksys::phys::WallCode::NoClimb &&
                wall_code != ksys::phys::WallCode::NoDashUpAndNoClimb) {
                if (contact_index2 > 0x2f) {
                    found = true;
                    break;
                }

                auto& contact = sWallContacts[contact_index2];
                contact.normal = -point->separating_normal;
                it.getPointPosition(&contact.position,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                contact.type = 2;
                contact.body = point->body_b;
                if (!wall_contacts.isFull())
                    wall_contacts.pushBack(&contact);
                if (wall_code == ksys::phys::WallCode::IceMakerBlock)
                    mFlags |= 0x8000000;
                found = true;
            }

            do {
                ++it;
            } while (it != end &&
                     it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
            ++contact_index2;
        }
    }

    if (found) {
        if (wall_contacts.size() >= 1) {
            sead::Vector3f sum_normal = sead::Vector3f::zero;
            sead::Vector3f sum_position = sead::Vector3f::zero;
            for (int i = 0; i < wall_contacts.size(); ++i) {
                const auto* contact = wall_contacts[i];
                sum_normal += contact->normal;
                sum_position += contact->position;
            }
            climb_body = wall_contacts[wall_contacts.size() - 1]->body;

            if (wall_contacts.size() > 1) {
                sum_normal.normalize();
                sum_position *= 1.0f / static_cast<f32>(wall_contacts.size());
            }

            avg_normal = sum_normal;
            avg_position = sum_position;
        }

        sead::Vector3f pos{mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]};
        if (avg_position.y < mtx.m[1][3]) {
            const bool within_range =
                !has_contacts || sead::Mathf::abs(mClimbPoint.y - avg_position.y) <= 1.0f;
            if (within_range) {
                pos.y = avg_position.y;
                mtx.m[1][3] = avg_position.y;
                mWallNormal = avg_normal;
                mClimbPoint = avg_position;
            }
        }

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setLayers(mLayerMaskBuilder);

        const sead::Vector3f ray_disp = -sead::Vector3f::ey;
        query.setStartAndDisplacementScaled(pos, ray_disp, cSphereRadius);

        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit_position;
            query.getHitPosition(&hit_position);
            if (mClimbPoint.y - hit_position.y < cSphereRadius) {
                const sead::Vector3f& hit_normal = query.getHitNormal();
                if (hit_normal.dot(sead::Vector3f::ey) > cLedgeTopNormalY) {
                    mClimbPoint = hit_position;
                    mWallNormal = hit_normal;
                    mtx.m[0][3] = hit_position.x;
                    mtx.m[1][3] = hit_position.y;
                    mtx.m[2][3] = hit_position.z;
                }
            }
        }
    }

    if (climb_body != nullptr) {
        sead::Matrix34f inv;
        sead::Matrix34CalcCommon<float>::inverse(inv, mtx);
        mClimbPointLocal = inv * mClimbPoint;
    }

    return climb_body;
}

// NON_MATCHING: codegen-only differences. Clang hoists the body's up axis and both probe offsets
// out of the probe loop here, while the original reloads the up axis and computes the offsets
// (including the doubling for the first probe) inside the loop. The contact normals are also
// accumulated with paired loads instead of separate ones, and the probe offsets are selected
// branchlessly. The control flow, call sequence, constants and field updates are identical.
bool PlayerClimbPhysics::calcStartWallNormal(sead::Vector3f* out, const sead::Matrix34f& mtx,
                                             const sead::Vector3f& dir) {
    bool found = false;
    *out = dir;

    const sead::Vector3f col1{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};

    for (int i = 0; i < 2; ++i) {
        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, cSphereRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        cast.getContactPointInfo()->setLayerMasks(mLayerMaskBuilder);

        // The first probe starts higher and reaches twice as far as the second one.
        sead::Vector3f start = mtx.getTranslation();
        f32 scale = 1.0f;
        if (i == 0) {
            start += col1 * cStartWallProbeUpStep * 2.0f;
            scale = 2.0f;
        } else {
            start += col1 * cStartWallProbeUpStep;
        }

        sead::Vector3f disp{mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]};
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f)
            disp = -dir;
        disp.y = 0.0f;
        disp.normalize();

        cast.setStartAndDisplacementScaled(start, disp, scale);
        ksys::phys::ShapeCast& shape_cast = cast;
        if (!shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes))
            continue;

        // The recorded contact normals point the same way as the wall, so sum and negate them to
        // obtain the outward wall normal.
        sead::Vector3f normal = sead::Vector3f::zero;
        auto* info = cast.getContactPointInfo();
        const auto end = info->end();
        for (auto it = info->begin(); it != end; ++it)
            normal -= it.getPoint()->separating_normal;

        const f32 length = normal.normalize();
        if (length == 0.0f)
            continue;

        // Reject surfaces that are almost horizontal (a floor or a ceiling) rather than a wall.
        sead::Vector3f cross;
        cross.setCross(normal, sead::Vector3f::ey);
        const f32 angle =
            sead::Mathf::atan2(cross.length(), normal.dot(sead::Vector3f::ey)) * cRadToDeg;
        if (angle <= cStartWallMinAngleDeg)
            continue;

        sead::Vector3f wall_normal{normal.x, 0.0f, normal.z};
        const f32 horizontal_length = wall_normal.normalize();
        if (horizontal_length == 0.0f)
            continue;

        // The second probe is rejected when its wall normal points back along the direction the
        // probe was cast in, i.e. when the wall is behind the player.
        const f32 dot = wall_normal.dot(disp);
        if (i != 0 && -dot >= cStartWallNormalDot)
            continue;

        *out = wall_normal;
        mRadiusScale = scale;
        found = true;
        break;
    }

    return found;
}

void PlayerClimbPhysics::stop() {
    mFixedCs->disable();
    mClimbBody->removeFromWorld();
}

// NON_MATCHING: the inlined quaternion and rotation matrix math is scheduled differently and the
// fallback unit quaternion materialises its constants in a different order; the same computations
// and calls are performed.
void PlayerClimbPhysics::start(ksys::phys::CharacterController* controller,
                               const sead::Vector3f& dir, bool use_wall_normal, bool use_dir) {
    sead::Matrix34f mtx;
    controller->getRigidBodyTransform(&mtx);

    sead::Vector3f normal = sead::Vector3f::zero;
    if (use_wall_normal && calcStartWallNormal(&normal, mtx, dir)) {
        mFlags |= 0x800;
    } else if (use_dir) {
        normal = dir;
        mFlags |= 0x800;
    }

    if (normal.x != 0.0f || normal.y != 0.0f || normal.z != 0.0f) {
        sead::Vector3f wall_normal{normal.x, 0.0f, normal.z};
        if (wall_normal.normalize() > 0.0f) {
            // Turn the body so that its forward axis faces the wall.
            sead::Quatf rotation;
            rotation.makeVectorRotation(mtx.getBase(2), -wall_normal);
            sead::Matrix33f rot_mtx;
            rot_mtx.fromQuat(rotation);

            // Only the orientation changes; the body keeps its position.
            const sead::Vector3f trans = mtx.getTranslation();
            sead::Matrix34CalcCommon<f32>::multiply(mtx, rot_mtx, mtx);
            mtx.setTranslation(trans);
            mFlags |= 0x400;
        }
    }

    mClimbBody->setTransform(mtx);
    mClimbBody->setLinearVelocity(sead::Vector3f::zero);
    mClimbBody->setAngularVelocity(sead::Vector3f::zero);
    mClimbBody->setGravityFactor(0.0f);
    mClimbBody->setAngularDamping(0.0f);
    mClimbBody->changeMotionType(ksys::phys::MotionType::Dynamic);
    controller->setRigidBodyCenterOfMassInLocal(sead::Vector3f::zero);
}

// NON_MATCHING: the components of the contact normal are read as a different pair of loads and
// the stores to mLowestContactPos/mLowestContactNormal are ordered differently; the same values
// are written.
void PlayerClimbPhysics::findLowestClimbContact(const sead::Vector3f& pos,
                                                const sead::Vector3f& col0,
                                                const sead::Vector3f& col1,
                                                const sead::Vector3f& col2) {
    f32 lowest_y = sead::Vector3f::zero.y;

    for (int i = 0; i < 2; ++i) {
        sead::Vector3f start = pos;
        sead::Vector3f disp = -col1;
        f32 scale = 0.0f;

        if (i == 0) {
            // Probe downwards from above the climb point.
            start += col1 * 0.5f;
            scale = 0.4f;
        } else if (i == 1) {
            // Probe towards the wall from just above the climb point.
            start += col1 * 0.1f;
            disp = col2;
            scale = 0.5f;
        }

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, cLowestContactRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        auto* info = cast.getContactPointInfo();
        info->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndDisplacementScaled(start, disp, scale);

        ksys::phys::ShapeCast& shape_cast = cast;
        int count = 0;
        if (shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
            auto it = info->begin();
            const auto end = info->end();
            while (it != end) {
                sead::Vector3f point_pos;
                it.getPointPosition(&point_pos,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

                const auto* point = it.getPoint();
                if (count == 0 || point_pos.y < lowest_y) {
                    const sead::Vector3f normal = point->separating_normal;
                    mFlags |= 0x20;
                    mLowestContactPos = point_pos;
                    mLowestContactNormal = -normal;
                    ++count;
                    lowest_y = point_pos.y;
                }

                ++it;
            }
        }

        if (i == 0 && count > 0)
            break;
    }
}

void PlayerClimbPhysics::checkGroundBelow(const sead::Matrix34f& mtx) {
    mFlags &= ~0x10;

    const sead::Vector3f up{mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]};
    const f32 dot = up.dot(sead::Vector3f::ey);
    sead::Vector3f cross;
    cross.setCross(up, sead::Vector3f::ey);
    const f32 tilt = sead::Mathf::atan2(cross.length(), dot);
    if (tilt * cRadToDeg > cGroundBelowMinTiltDeg) {
        sead::Vector3f pos;
        mClimbBody->getPosition(&pos);
        const sead::Vector3f end = pos - sead::Vector3f::ey * cGroundBelowReach;

        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::Player, nullptr, 0x80,
            ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, cSphereRadius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
        auto* info = cast.getContactPointInfo();
        info->setLayerMasks(mLayerMaskBuilder);
        cast.setStartAndEnd(pos, end);
        ksys::phys::ShapeCast& shape_cast = cast;
        shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);

        if (cast.hasHit()) {
            sead::Vector3f hit_pos = sead::Vector3f::zero;
            const auto it = info->begin();
            if (it != info->end()) {
                const sead::Vector3f neg_normal = -it.getPoint()->separating_normal;
                const f32 dot = neg_normal.dot(sead::Vector3f::ey);
                sead::Vector3f cross;
                cross.setCross(neg_normal, sead::Vector3f::ey);
                const f32 angle = sead::Mathf::atan2(cross.length(), dot);
                if (angle * cRadToDeg <= mWallAngleMax) {
                    it.getHitPosition(&hit_pos, cast);
                    mFlags |= 0x10;
                }
            }
        }
    }
}

// NON_MATCHING: the four wall code equality tests are combined into a single bit test with
// conditional comparisons instead of being compared one by one, and the argument setup calls are
// scheduled differently; the same checks are performed.
bool PlayerClimbPhysics::shapeCastClimbLedge(bool use_small_body, const sead::Vector3f& pos,
                                             const sead::Vector3f& col0, const sead::Vector3f& col1,
                                             bool check_ledge, const sead::Vector3f& probe_pos,
                                             const sead::Vector3f& probe_dir, bool unused) {
    ksys::phys::ShapeCastWithInfo cast(use_small_body ? mClimbEndCheckS : mClimbEndCheck, 0x80,
                                       ksys::phys::ShapeCast::Mode::StopAtFirstHit,
                                       sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
    auto* info = cast.getContactPointInfo();
    info->setLayerMasks(mLayerMaskBuilder);

    // Tilt the probe shape around the horizontal axis so that the cast reaches over the ledge.
    sead::Quatf rotation;
    rotation.setAxisAngle(col0, cLedgeProbeAngleDeg);
    sead::Matrix33f rot_mtx;
    rot_mtx.fromQuat(rotation);

    const sead::Vector3f start = probe_pos + sead::Vector3f::ey * cLedgeProbeStartOffset;
    const sead::Vector3f end = start + rot_mtx * probe_dir * cLedgeProbeLength;

    cast.setStartAndEnd(start, end);
    ksys::phys::ShapeCast& shape_cast = cast;
    if (!shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No)) {
        // Fall back to a straight downward cast from the start position.
        cast.setStartAndDisplacementScaled(start, sead::Vector3f::ey, -cLedgeProbeLength);
        if (!shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::No)) {
            mFlags |= 0x40;
            return false;
        }
    }

    if (cast.hasHitAtStart())
        return false;

    auto it = info->begin();
    sead::Vector3f hit_pos;
    it.getHitPosition(&hit_pos, cast);
    const auto end_it = info->end();

    while (it != end_it) {
        const auto* point = it.getPoint();

        if (point->material_mask_b.getWallCode() == ksys::phys::WallCode::NoClimb ||
            point->material_mask_b.getWallCode() == ksys::phys::WallCode::NoDashUpAndNoClimb ||
            point->material_mask_b.getWallCode() == ksys::phys::WallCode::LadderSide ||
            point->material_mask_b.getWallCode() == ksys::phys::WallCode::Slip ||
            point->material_mask_b.getFloorCode() == ksys::phys::FloorCode::Slip) {
            ++it;
            continue;
        }

        const sead::Vector3f normal = point->separating_normal;
        sead::Vector3f point_pos;
        it.getPointPosition(&point_pos, ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
        mLedgeTopPos = point_pos;

        const sead::Vector3f neg_normal = -normal;
        const f32 dot = neg_normal.dot(sead::Vector3f::ey);
        sead::Vector3f cross;
        cross.setCross(neg_normal, sead::Vector3f::ey);
        const f32 angle = sead::Mathf::atan2(cross.length(), dot);
        if (angle * cRadToDeg < mWallAngleMax) {
            const auto motion_type = point->body_b->getMotionType();
            mFlags |= use_small_body ? 0x4400008 : 0x4400000;
            if (motion_type != ksys::phys::MotionType::Fixed)
                mFlags |= 0x40000;

            const auto floor_code = point->material_mask_b.getFloorCode();
            if (floor_code == ksys::phys::FloorCode::TopBroadleafTree) {
                mFlags |= 0x1000;
                if (getShapeWorldPosition(&mLedgeTopPos, point->body_b, point->shape_key_b))
                    mFlags |= 0x4000;
            } else if (floor_code == ksys::phys::FloorCode::TopConiferousTree) {
                if (getShapeWorldPosition(&mLedgeTopPos, point->body_b, point->shape_key_b))
                    mFlags |= 0x6000;
            }

            const f32 wall_dot = mWallNormal.dot(neg_normal);
            sead::Vector3f wall_cross;
            wall_cross.setCross(mWallNormal, neg_normal);
            mWallAngle = sead::Mathf::atan2(wall_cross.length(), wall_dot) * cRadToDeg;

            mLedgeDir.set(mLedgeTopPos.x - (pos.x + col1.x * cLedgeTopUpOffset), 0.0f,
                          mLedgeTopPos.z - (pos.z + col1.z * cLedgeTopUpOffset));
            mLedgeDir.normalize();
            return true;
        }

        ++it;
    }

    return false;
}

}  // namespace uking::act
