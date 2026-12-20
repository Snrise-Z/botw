#include "Game/Actor/System/actMotorcycleMgr.h"

#include <codec/seadHashCRC32.h>
#include <container/seadBuffer.h>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/World/worldManager.h"

namespace uking {

// NON_MATCHING: createInstance's inlined constructor zero-initialises the spawn fields and the
// spawn-marker effect with a different store grouping and instruction order.
SEAD_SINGLETON_DISPOSER_IMPL(MotorcycleMgr)

bool MotorcycleMgr::hasMotorcycle() const {
    return mProcLink.hasProc();
}

void MotorcycleMgr::effectFadeXLink() {
    if (mSpawnMarkerEffect.isValid())
        mSpawnMarkerEffect.fadeXLink();
}

bool MotorcycleMgr::checkIsActorRidingMotorcycle(ksys::act::Actor* actor) {
    auto* ride_info = actor->getRideInfo();
    if (ride_info && mProcLink.hasProc() && ride_info->mRiddenActorLink == mProcLink)
        return true;

    return false;
}

// NON_MATCHING: the compiler lays out the allowed and prohibited return paths in the opposite
// order and reuses one more register for the shift; the returned value is identical.
bool MotorcycleMgr::isAllowed(const sead::Vector3f& pos, uking::act::IPlayer* player) {
    if (!player)
        player = ksys::act::ActorSystem::instance()->getPlayerIPlayer();

    if (player && player->isInNoMotorcycleIndoorArea())
        return false;

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        const u32 offset = static_cast<u32>(world_mgr->getClimate(pos)) - 5;
        if (offset >= 15)
            return true;
        return (0x3cfe >> (offset & 0x7fff)) & 1;
    }

    return true;
}

bool MotorcycleMgr::checkAndStartQueryNavMesh(uking::act::IPlayer* player) {
    if (mSpawnUsabilityState != 0)
        return false;

    return startSpawnNavMeshQuery(mSpawnPos, player);
}

// NON_MATCHING: the player pointer is kept in a callee-saved register instead of the argument
// register and the query fields are stored in a different order; the query is the same.
bool MotorcycleMgr::startSpawnNavMeshQuery(const sead::Vector3f& spawn_pos,
                                           uking::act::IPlayer* player) {
    if (mSpawnQueryState == SpawnQueryState::Querying)
        return false;

    if (!player)
        player = ksys::act::ActorSystem::instance()->getPlayerIPlayer();

    if (player && player->isInNoMotorcycleIndoorArea())
        return false;

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        const u32 offset = static_cast<u32>(world_mgr->getClimate(spawn_pos)) - 5;
        if (offset < 15 && ((0x3cfe >> (offset & 0x7fff)) & 1) == 0)
            return false;
    }

    auto* heap = ksys::phys::HavokAI::instance()->getQueryRequestPool()->getHeap();
    auto* request = static_cast<ksys::phys::NavMeshGoalQuery*>(
        heap->alloc(sizeof(ksys::phys::NavMeshGoalQuery), 8));
    if (!request) {
        mQuery = nullptr;
        return false;
    }

    mQuery = new (request) ksys::phys::NavMeshGoalQuery;
    mQuery->mPosition = spawn_pos;
    mQuery->mMaxDistance = 2.0f;
    mQuery->mRadius = 2.0f;
    mQuery->mCharacterType = 1;
    ksys::phys::HavokAI::instance()->submitQuery(mQuery);

    mSpawnMtx.setTranslation(spawn_pos);

    ksys::act::ActorLinkConstDataAccess accessor;
    player->getActorViaAccessor(&accessor);
    mPlayerPos = accessor.getActorMtx().getTranslation();

    mSpawnQueryState = SpawnQueryState::Querying;
    return true;
}

// NON_MATCHING: clang schedules the quaternion and matrix elements differently, keeps the
// rotation matrix in vector registers and folds the half-angle constant differently; the computed
// spawn matrix is identical.
void MotorcycleMgr::calcSpawnMtx(sead::Matrix34f* mtx) {
    sead::Vector3f look;
    f32 radian;
    if (cam::getCameraLookVectorMaybe(&look))
        radian = sead::Mathf::atan2(look.x, look.z) + sead::Mathf::piHalf();
    else
        radian = sead::Mathf::piHalf();

    sead::Quatf normal_quat;
    normal_quat.makeVectorRotation(sead::Vector3f::ey, mSpawnNormal);

    sead::Matrix34f base = sead::Matrix34f::ident;
    base.fromQuat(normal_quat);

    sead::Quatf yaw_quat;
    yaw_quat.setAxisRadian(sead::Vector3f::ey, radian);

    sead::Matrix34f yaw_mtx;
    yaw_mtx.fromQuat(yaw_quat);

    sead::Matrix34f result;
    result.setMul(base, yaw_mtx);
    result.setTranslation(mSpawnPos);
    *mtx = result;
}

// NON_MATCHING: the compiler evaluates the position offsets with vector instructions and in a
// different order, and uses a larger stack frame; the casts are the same.
bool MotorcycleMgr::spawnMotorcycle_x(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                      ksys::phys::RayCastBodyQuery* cast) {
    auto* query = mQuery;
    if (query->mKind == 0x17 && mSpawnPosOnGroundMaybe) {
        cast->setStart(query->mPosition);
        cast->setEnd(query->mPosition + sead::Vector3f(0.0f, -1.0f, 0.0f));
    } else {
        cast->setStart(query->mPosition + sead::Vector3f(0.0f, 3.0f, 0.0f));
        cast->setEnd(query->mPosition + sead::Vector3f(0.0f, -2.0f, 0.0f));
    }

    if (!cast->worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    if (auto* body = cast->getHitRigidBody()) {
        if (body->getMotionType() == ksys::phys::MotionType::Dynamic)
            return false;
    }

    const auto wall = cast->getMaterialMask().getWallCode();
    if (wall == ksys::phys::WallCode::NoDashUpAndNoClimb)
        return false;

    if (wall == ksys::phys::WallCode::NoClimb &&
        sead::SafeString(cast->getMaterialMask().getSubMaterialName()) ==
            sead::SafeString("Stone_DgnLight"))
        return false;

    if (cast->getHitNormal().y < sead::Mathf::cos(sead::Mathf::deg2rad(50.0f)))
        return false;

    cast->getHitPosition(hit_pos);
    *hit_normal = cast->getHitNormal();
    return true;
}

// NON_MATCHING: the compiler schedules the basis arithmetic differently and keeps more of the
// intermediate results in registers; the forward, side and normal vectors are identical.
bool MotorcycleMgr::spawnMotorcycle_x_1(sead::Vector3f* forward, sead::Vector3f* side,
                                        sead::Vector3f* normal, const sead::Vector3f& dir) {
    constexpr u32 cBasisAngleIdx = 0x13B13000;
    const f32 sin = sead::Mathf::sinIdx(cBasisAngleIdx);
    const f32 cos = sead::Mathf::cosIdx(cBasisAngleIdx);

    forward->x = dir.x * cos + dir.z * sin;
    forward->y = 0.0f;
    forward->z = dir.z * cos - dir.x * sin;

    f32 length = sead::Mathf::sqrt(forward->x * forward->x + forward->z * forward->z);
    if (length > 0.0f) {
        const f32 inv = 1.0f / length;
        forward->x *= inv;
        forward->y *= inv;
        forward->z *= inv;
    }

    if (length == 0.0f)
        return false;

    const f32 dot = forward->x * normal->x + forward->y * normal->y + forward->z * normal->z;
    normal->x = forward->x * dot;
    normal->z = dot * forward->z;
    normal->y = forward->y * dot;

    f32 remaining = 1.0f - dot * dot;
    if (remaining <= 0.0f)
        remaining = 0.0f;
    normal->y = sead::Mathf::sqrt(remaining);

    side->x = forward->x - normal->x * dot;
    side->y = forward->y - normal->y * dot;
    side->z = forward->z - normal->z * dot;

    length = sead::Mathf::sqrt(side->x * side->x + side->y * side->y + side->z * side->z);
    if (length > 0.0f) {
        const f32 inv = 1.0f / length;
        side->x *= inv;
        side->y *= inv;
        side->z *= inv;
    }

    if (length == 0.0f)
        *side = *forward;

    return true;
}

// NON_MATCHING: the two ray origins are computed in a different order and with a different
// register allocation; both casts are the same.
bool MotorcycleMgr::spawnMotorcycle_x_0(const sead::Vector3f& pos, const sead::Vector3f& extent,
                                        const sead::Vector3f& offset,
                                        ksys::phys::RayCastBodyQuery* cast) {
    sead::Vector3f base = offset * 1.3f + pos;

    sead::Vector3f start = base + extent * 0.5f;
    sead::Vector3f end = base - extent * 0.5f;
    cast->setStart(start);
    cast->setEnd(end);
    if (!cast->worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    base = pos - offset * 1.1f;
    start = base + extent * 0.5f;
    end = base - extent * 0.5f;
    cast->setStart(start);
    cast->setEnd(end);
    return cast->worldRayCast(ksys::phys::ContactLayerType::Entity);
}

// NON_MATCHING: the compiler devirtualises executeQuery and schedules the basis arithmetic
// differently; the casts, their order and the returned value are the same.
bool MotorcycleMgr::isSpawnSpaceClear(const sead::Vector3f& pos, sead::Vector3f* dir,
                                      sead::Vector3f* normal,
                                      ksys::phys::InstanceSet* instance_set) {
    ksys::phys::ShapeCastWithInfo cast(mBody, 4, ksys::phys::ShapeCast::Mode::StopAtFirstHit,
                                       sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    if (instance_set)
        mBody->setSystemGroupHandler(instance_set->getAssignedSystemGroupHandler(
            static_cast<u32>(ksys::phys::ContactLayerType::Entity)));

    auto* info = cast.getContactPointInfo();
    info->subscribeAllLayers();
    info->unsubscribeLayer(ksys::phys::ContactLayer::EntityWater);

    const sead::Vector3f start = pos + *dir * 0.5f;
    cast.setStartAndEnd(start, start);

    sead::Matrix33f rotation;
    rotation.setBase(0, dir->cross(*normal));
    rotation.setBase(1, *dir);
    rotation.setBase(2, *normal);
    cast.setRotation(rotation);

    mBody->setGroundHitType(ksys::phys::GroundHit::Animal);
    if (cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes))
        return false;

    mBody->setGroundHitType(ksys::phys::GroundHit::Player);
    return !cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);
}

// NON_MATCHING: the compiler devirtualises executeQuery and orders the cast setup and the contact
// iteration differently; the checked condition is the same.
bool MotorcycleMgr::spawnMotorcycle_x_6(const sead::Vector3f& pos, sead::Vector3f* dir,
                                        ksys::phys::InstanceSet* instance_set) {
    ksys::phys::SystemGroupHandler* group_handler = nullptr;
    if (instance_set)
        group_handler = instance_set->getAssignedSystemGroupHandler(
            static_cast<u32>(ksys::phys::ContactLayerType::Sensor));

    ksys::phys::SphereCast cast(ksys::phys::ContactLayer::SensorHitOnlyInDoor,
                                ksys::phys::GroundHit::HitAll, group_handler, 0x10,
                                ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero,
                                0.5f, sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    auto* info = cast.getContactPointInfo();
    info->subscribeLayer(ksys::phys::ContactLayer::SensorInDoor);

    const f32 radius = mBody->getRadius() + 0.5f;
    const sead::Vector3f start = pos + *dir * radius;
    cast.setStartAndEnd(start, start);

    if (!cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes))
        return false;

    // Every recorded contact must be on a face whose material mask has bit 22 set.
    for (auto it = info->begin(); it != info->end(); ++it) {
        if (((*it)->material_mask_b.getRawData() & 0x400000) == 0)
            return false;
    }

    return true;
}

// NON_MATCHING: the compiler keeps the name buffer in different registers, orders the carry box
// reads differently and uses a signed comparison for the loop bound; the queued energy is the same.
bool MotorcycleMgr::setPendingEnergyFromCarryBox(s32* num_items, s32* num_fairies) {
    auto* carry_box_mgr = PlayerCarryBoxMgr::instance();
    if (!carry_box_mgr)
        return false;

    sead::FixedSafeString<64> names[5];
    sead::Buffer<sead::FixedSafeString<64>> names_buffer(names);

    if (num_items && num_fairies) {
        *num_fairies = carry_box_mgr->getNumFairyMaterials();
        *num_items = carry_box_mgr->getNumCarryBoxItems() - *num_fairies;
    }

    carry_box_mgr->consumeCarriedBoxContents(nullptr, &names_buffer);

    u32 hashes[6] = {};
    for (s32 i = 0; i < names_buffer.size(); ++i) {
        const s32 index = i < 5 ? i : 0;
        hashes[index] = sead::HashCRC32::calcStringHash(names_buffer[i].cstr());
    }

    mPendingEnergy = calcMotorcycleEnergyFromItemHashes(hashes);
    if (mPendingEnergy > 0.0f)
        return true;

    carry_box_mgr->mFlags.reset(PlayerCarryBoxMgr::Flag::IsInactive);
    return false;
}

}  // namespace uking
