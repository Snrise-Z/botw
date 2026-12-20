#include "Game/Actor/System/actMotorcycleMgr.h"

#include <codec/seadHashCRC32.h>
#include <container/seadBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/World/worldManager.h"

namespace uking {

namespace {
/// Energy added for a carried item that has no "motorcycleEnergy" parameter. The original reads
/// this from a larger static parameter table.
f32 cDefaultEnergyAdd = 66.666664f;

/// Enables the layers that a spawn position search may hit: the world's ground and water as well
/// as trees and air walls.
void enableSpawnSearchLayers(ksys::phys::RayCastBodyQuery* cast) {
    cast->enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    cast->enableLayer(ksys::phys::ContactLayer::EntityTree);
    cast->enableLayer(ksys::phys::ContactLayer::EntityWater);
    cast->enableLayer(ksys::phys::ContactLayer::EntityAirWall);
    cast->enableLayer(ksys::phys::ContactLayer::EntityGround);
    cast->enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    cast->enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
}
}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(MotorcycleMgr)

bool MotorcycleMgr::hasMotorcycle() const {
    return mProcLink.hasProc();
}

void MotorcycleMgr::effectFadeXLink() {
    if (mSpawnMarkerEffect.effect.isValid())
        mSpawnMarkerEffect.effect.fadeXLink();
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
    ksys::phys::HavokAI::instance()->submitQuery(
        reinterpret_cast<ksys::phys::NavMeshQueryRequest*>(mQuery));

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
    if (query->mKind == 0x17 && mSpawnPosOnWaterMaybe) {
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
// iteration differently.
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

    // If the cast hit something, every recorded contact must be on a face whose material mask has
    // bit 22 set; a cast that hit nothing means the space is clear.
    if (cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
        for (auto it = info->begin(); it != info->end(); ++it) {
            if (((*it)->material_mask_b.getRawData() & 0x400000) == 0)
                return false;
        }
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

    MotorcycleEnergy energy{};
    for (s32 i = 0; i < names_buffer.size(); ++i) {
        const s32 index = i < 5 ? i : 0;
        energy.item_hashes[index] = sead::HashCRC32::calcStringHash(names_buffer[i].cstr());
    }

    mPendingEnergy = calcMotorcycleEnergyFromItemHashes(&energy);
    if (mPendingEnergy > 0.0f)
        return true;

    carry_box_mgr->mFlags.reset(PlayerCarryBoxMgr::Flag::IsInactive);
    return false;
}

// NON_MATCHING: the compiler hoists the load of the static default energy out of the loop,
// schedules the hash comparison differently and swaps the add and multiply accumulators between
// registers; the computed energy is the same.
f32 MotorcycleMgr::calcMotorcycleEnergyFromItemHashes(MotorcycleEnergy* energy) {
    bool cached = true;
    for (s32 i = 0; i < 5; ++i) {
        if (energy->item_hashes[i] != mSavedEnergy.item_hashes[i]) {
            cached = false;
            break;
        }
    }

    if (cached) {
        energy->energy = mSavedEnergy.energy;
        return energy->energy;
    }

    f32 add = 0.0f;
    f32 multiply = 1.0f;
    for (s32 i = 0; i < 5; ++i) {
        const u32 hash = energy->item_hashes[i];
        if (hash != 0) {
            al::ByamlIter actor_iter;
            al::ByamlIter energy_iter;
            if (ksys::act::InfoData::instance()->getActorIter(&actor_iter, hash)) {
                if (actor_iter.tryGetIterByKey(&energy_iter, "motorcycleEnergy")) {
                    f32 value = 0;
                    if (energy_iter.tryGetFloatByKey(&value, "add"))
                        add += value;
                    if (energy_iter.tryGetFloatByKey(&value, "multiply"))
                        multiply *= value;
                } else {
                    add += cDefaultEnergyAdd;
                }
            }
        }
        mSavedEnergy.item_hashes[i] = energy->item_hashes[i];
    }

    energy->energy = multiply * add;
    mSavedEnergy.energy = energy->energy;
    return energy->energy;
}

void MotorcycleMgr::applyPendingEnergy() {
    if (mPendingEnergy > 0.0f) {
        auto* carry_box_mgr = PlayerCarryBoxMgr::instance();
        if (carry_box_mgr) {
            mEnergy = sead::Mathf::clampMax(mEnergy + mPendingEnergy, 1000.0f);
            mPendingEnergy = 0;
            carry_box_mgr->finishCarryBoxDemo();
        }
    }
}

f32 MotorcycleMgr::calcMotorcycleEnergyFromCarriedItems() {
    auto* carry_box_mgr = PlayerCarryBoxMgr::instance();
    if (!carry_box_mgr)
        return 0.0f;

    MotorcycleEnergy energy{};
    for (s32 i = 0; i < 5; ++i) {
        auto* link = carry_box_mgr->getBoxItemActorLink(i);
        if (!link)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(link, &accessor))
            energy.item_hashes[i] = sead::HashCRC32::calcStringHash(accessor.getName().cstr());
    }

    return calcMotorcycleEnergyFromItemHashes(&energy);
}

// NON_MATCHING: the compiler schedules the energy zero-initialisation and the loop exit
// differently, keeps the accessor fields in different registers and turns the index clamp into an
// unsigned comparison; the resulting energy is the same.
f32 MotorcycleMgr::calcMotorcycleEnergyWithExtraItem(const sead::SafeString& item) {
    auto* carry_box_mgr = PlayerCarryBoxMgr::instance();

    MotorcycleEnergy energy{};
    s32 empty_index = -1;
    if (carry_box_mgr) {
        for (s32 i = 0; i < 5; ++i) {
            auto* link = carry_box_mgr->getItemActorLink(i);
            if (!link) {
                if (empty_index == -1)
                    empty_index = i;
                continue;
            }

            ksys::act::ActorLinkConstDataAccess accessor;
            if (!ksys::act::acquireActor(link, &accessor)) {
                if (empty_index == -1)
                    empty_index = i;
                continue;
            }

            energy.item_hashes[i] = sead::HashCRC32::calcStringHash(accessor.getName().cstr());
        }
    } else {
        empty_index = 0;
    }

    if (empty_index != -1 && !item.isEmpty()) {
        const s32 index = empty_index < 5 ? empty_index : 0;
        energy.item_hashes[index] = sead::HashCRC32::calcStringHash(item.cstr());
    }

    return calcMotorcycleEnergyFromItemHashes(&energy);
}

void MotorcycleMgr::forwardEventJoinRequestToMotorcycle(void* request) {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mProcLink.getProc(nullptr, nullptr));
    if (actor)
        actor->forwardEventJoinRequestToConnectedActors(request);
}

void MotorcycleMgr::setMotorcycleExcludedFromEvents() {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mProcLink.getProc(nullptr));
    if (actor)
        actor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, true);
}

// NON_MATCHING: the compiler schedules the ray arithmetic differently, keeps the intermediate
// vectors in different registers and uses a larger stack frame; the cast positions and the
// returned value are the same.
bool MotorcycleMgr::findSpawnPosInFrontOfPlayer(sead::Vector3f* out_pos,
                                                sead::Vector3f* out_normal) {
    mSpawnPosOnWaterMaybe = false;

    sead::Vector3f player_pos = uking::act::getPlayerPosition();
    player_pos.y += 1.5f;

    sead::Vector3f camera_pos;
    cam::getCameraPositionMaybe(&camera_pos);

    sead::Vector3f dir = player_pos - camera_pos;
    dir.y = 0.0f;
    const f32 length = dir.length();
    if (length > 0.0f) {
        const f32 inv = 1.0f / length;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }

    const f32 search_distance = 8.0f;
    const sead::Vector3f search_end =
        player_pos + dir * search_distance -
        sead::Vector3f::ey * (search_distance * sead::Mathf::tan(sead::Mathf::deg2rad(50.0f)));

    ksys::phys::RayCastBodyQuery cast(nullptr, ksys::phys::GroundHit::HitAll);
    enableSpawnSearchLayers(&cast);
    cast.setStartAndDisplacementScaled(player_pos, dir, search_distance);
    if (cast.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        cast.getHitPosition(out_pos);
        cast.getHitNormal(out_normal);
        if (out_normal->y < sead::Mathf::cos(sead::Mathf::deg2rad(50.0f)))
            return true;

        auto* body = cast.getHitRigidBody();
        mSpawnPosOnWaterMaybe =
            body && body->getContactLayer() == ksys::phys::ContactLayer::EntityWater;
        return false;
    }

    ksys::phys::RayCastBodyQuery cast_down(nullptr, ksys::phys::GroundHit::HitAll);
    enableSpawnSearchLayers(&cast_down);
    cast_down.setStartAndEnd(player_pos + dir * search_distance, search_end);
    if (cast_down.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        cast_down.getHitPosition(out_pos);
        cast_down.getHitNormal(out_normal);
        if (out_normal->y < sead::Mathf::cos(sead::Mathf::deg2rad(50.0f)))
            return true;

        auto* body = cast_down.getHitRigidBody();
        mSpawnPosOnWaterMaybe =
            body && body->getContactLayer() == ksys::phys::ContactLayer::EntityWater;
        return false;
    }

    *out_pos = player_pos + dir * search_distance;
    *out_normal = sead::Vector3f::ey;
    return true;
}

// NON_MATCHING: the compiler tests the spawn usability state in the opposite order, keeps the
// sound event in a different register and uses a larger stack frame; the played sounds and the
// handle state are the same.
void MotorcycleMgr::playAppearPointSounds() {
    if (mSpawnUsabilityState == -1 || mSpawnUsabilityState == 1) {
        auto* event = previewSLink().getEvent();
        if (event && event->getCreateId() == u32(previewSLink().getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                previewSLink().getEvent(), "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(
                    previewSLink().getEvent()->getAssetCallTable()->keyNamePos));
            event->fade(-1);
            previewSLink().reset();
        }
    } else if (mSpawnUsabilityState == 0) {
        auto* event = previewSLink().getEvent();
        if (!event || event->getCreateId() != u32(previewSLink().getCreateId()))
            ksys::ui::playSound("BikeAppearPointPreview", &previewSLink());
    }

    if (mAppearPointDecidePending) {
        if (mAppearPointDecideSoundEnabled)
            ksys::ui::playSound("BikeAppearPointDecide", nullptr);
        mAppearPointDecidePending = false;
    }
}

bool MotorcycleMgr::prepareNewSpawn(uking::act::IPlayer* player) {
    if (mSpawnQueryState == SpawnQueryState::Querying)
        return false;

    findSpawnPosInFrontOfPlayer(&mSpawnPos, &mSpawnNormal);

    if (!player)
        player = ksys::act::ActorSystem::instance()->getPlayerIPlayer();

    if (player && player->isInNoMotorcycleIndoorArea())
        return false;

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        const u32 offset = static_cast<u32>(world_mgr->getClimate(mSpawnPos)) - 5;
        if (offset <= 14 && ((0x3cfe >> (offset & 0x7fff)) & 1) == 0)
            return false;
    }

    return true;
}

bool MotorcycleMgr::getMotorcyclePos(sead::Vector3f* out) {
    if (!mProcLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mProcLink, &accessor);
    const sead::Matrix34f& mtx = accessor.getActorMtx();
    out->x = mtx.m[0][3];
    out->y = mtx.m[1][3];
    out->z = mtx.m[2][3];
    return true;
}

bool MotorcycleMgr::getMotorcycleMainBodyMtx(sead::Matrix34f* mtx) {
    if (!mProcLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mProcLink, &accessor);
    accessor.getRigidBodyMtx(mtx);
    return true;
}

bool MotorcycleMgr::isMotorcycle(ksys::act::Actor* actor) {
    if (!actor)
        return false;

    return mProcLink.hasProcById(actor);
}

}  // namespace uking
