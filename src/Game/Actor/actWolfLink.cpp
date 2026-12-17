#include "Game/Actor/actWolfLink.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiIsAliveEnemyOrWolfOrBearActorFilter.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCureItem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"

namespace uking::act {

void* WolfLink::SetTargetMessageSender::getUserData() {
    return nullptr;
}

void* WolfLink::ClearTargetMessageSender::getUserData() {
    return nullptr;
}

bool WolfLink::SensorAttackPlayerFilter::invoke(
    const sead::Vector3f& position, const sead::Vector3f& direction,
    const ksys::phys::MaterialMask& material_mask_a,
    const ksys::phys::MaterialMask& material_mask_b, ksys::phys::RigidBody* body_a,
    ksys::phys::RigidBody* body_b, AtkSensor* attack_sensor, TgtSensor* target_sensor) {
    return body_a->getContactLayer() == ksys::phys::ContactLayer::SensorAttackPlayer;
}

// NON_MATCHING: register allocation and a few equivalent expression forms differ (the bounded
// indexing of mTimers is folded differently and the sensor index clamp is expressed with the
// opposite condition); the branches and the algorithm are identical.
bool WolfLink::searchWolfLinkTarget(f32 search_range, s32 sensor_type, s32 search_type,
                                    s32 priority) {
    const auto* wolf_param = getParam()->getRes().mGParamList->getWolfLink();
    if (!wolf_param)
        return false;

    if (getTargetInfo().mTargetLink.hasProc() && search_type == mSearchType &&
        mTimers[5].value > sead::Mathf::epsilon()) {
        return true;
    }

    auto* awareness = mAwareness;
    if (!awareness)
        return false;

    s32 sensor_index = sensor_type;
    if (sensor_index == 0x539)
        sensor_index = 0;
    if (u32(sensor_index) >= 4)
        sensor_index = 0;

    auto* sensor = awareness->getSensor(sensor_index);
    if (!sensor)
        return false;

    const s32 num_sources = sensor->getSourcePool().getNumSources();
    if (num_sources == 0)
        return false;

    const f32 search_range_sq = search_range * search_range;
    const sead::Vector3f wolf_pos = mMtx.getTranslation();
    const bool filtered = sensor_type == 0x539;

    uking::ai::IsAliveEnemyOrWolfOrBearActorFilter filter;

    ksys::act::AwarenessSource* best_source = nullptr;
    bool best_is_restricted = false;

    for (s32 i = 0; i < num_sources; ++i) {
        ksys::act::AwarenessSource* source;
        if (filtered) {
            source = sensor->getSourcePool().getNextSource(&filter);
            if (!source)
                break;
        } else {
            source = sensor->getSourcePool().getSource(i);
            if (!source)
                continue;
        }

        ksys::act::BaseProcLink* link = &source->getTargetLink();
        if (!link->hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(link, &accessor) || accessor.hasTag(0x7993f871))
            continue;

        const sead::Matrix34f& target_mtx = accessor.getActorMtx();
        const sead::Vector3f target_pos = target_mtx.getTranslation();
        const sead::Vector3f& player_pos = getPlayerPosition();

        const f32 wolf_dx = wolf_pos.x - target_pos.x;
        const f32 wolf_dz = wolf_pos.z - target_pos.z;
        if (search_range_sq < wolf_dx * wolf_dx + wolf_dz * wolf_dz)
            break;

        const f32 player_dx = player_pos.x - target_pos.x;
        const f32 player_dz = player_pos.z - target_pos.z;
        if (search_range_sq < player_dx * player_dx + player_dz * player_dz)
            continue;

        if (sead::Mathf::abs(wolf_pos.y - target_pos.y) > 6.0f)
            continue;

        const u32 actor_id = accessor.getId();
        bool is_restricted = false;
        bool type_allowed = false;
        const s32 restricted_index = findRestrictedTargetIndex(actor_id);
        if (restricted_index != -1) {
            is_restricted = true;
            if (const auto* target = mRestrictedTargets.get(restricted_index)) {
                const u32 type = target->mType;
                if (type <= 7)
                    type_allowed = (0x94 >> type) & 1;
            }
        }

        if ((!best_is_restricted && best_source) || (is_restricted && !type_allowed))
            continue;

        bool accepted = false;
        switch (search_type) {
        case 1: {
            const bool is_lod_far = ksys::act::isActorLodFar(accessor);
            bool can_target = !is_lod_far;

            if (accessor.hasTag(0xa4c7ba34)) {
                if (is_lod_far)
                    break;
            } else {
                const sead::SafeString& profile = accessor.getProfile();
                if (profile == "GiantEnemy" || profile == "LastBoss") {
                    if (is_lod_far)
                        break;
                } else if (profile == "SiteBoss") {
                    if (is_lod_far)
                        break;
                } else {
                    if (getEnemyStateForTargetMaybe(accessor) == 1)
                        break;
                    can_target = true;
                }
            }

            if (auto* rideable = ksys::act::acc::getHorseOptions(accessor)) {
                if ((rideable->getProcLink().mRideState & 0xff) == 1 ||
                    rideable->getProcLink().mAppliedRideState == 1) {
                    can_target = false;
                }
            }

            sead::Vector3f nav_mesh_pos;
            if (!isNavMeshFaceTraversableAtPos(3.0f, 0, getNavMeshCharacter(), &nav_mesh_pos)) {
                if (accessor.getName().findIndex("_Guard_") != -1) {
                    addRestrictedTarget(link, 7);
                    is_restricted = true;
                } else {
                    addRestrictedTarget(link, 5);
                    break;
                }
            }

            if (!can_target)
                break;
            accepted = true;
            break;
        }
        case 2: {
            if (!accessor.hasTag(0xf535e420) || !accessor.hasTag(0x14185415))
                break;

            const auto* cure_item = accessor.getGParamList()->getCureItem();
            if (!cure_item || cure_item->mHitPointRecover.ref() <= 0)
                break;

            bool alive = true;
            if (accessor.getProfile() == "CapturedActor") {
                if (!accessor.hasTag(0x66f76965))
                    alive = accessor.actorGetLife() < 1;
            }

            if (!alive)
                break;

            if (!isBgGroundHitFromAccess(accessor)) {
                const sead::Matrix34f& mtx = accessor.getActorMtx();
                const sead::Vector3f pos = mtx.getTranslation();

                sead::Vector3f aabb_a;
                sead::Vector3f aabb_b;
                ksys::act::acc::getAabb(accessor, &aabb_a, &aabb_b);

                const f32 offset = 2.0f * (aabb_b.y - aabb_a.y);
                const sead::Vector3f ellipsoid_pos = pos - offset * sead::Vector3f::ey;

                sead::Vector3f ground_pos;
                calcEllipsoidPointTowardsPos(&ground_pos, mtx, aabb_a, ellipsoid_pos);
                if (!hasNavMeshGroundBelowPos(ground_pos, wolf_param->mMaxHeightHealable.ref()))
                    break;
            }

            accepted = true;
            break;
        }
        case 3: {
            if (ksys::act::isActorLodFar(accessor))
                break;

            if (!ksys::act::isPreyOrSwarm(link) || ksys::act::isWolfOrBear(link) ||
                !ksys::act::actorIsAlive(link))
                break;

            if (accessor.hasTag(0x5ad0d068) || accessor.hasTag(0x294c7640) ||
                accessor.hasTag(0xfa5c683e))
                break;

            bool can_target = true;
            if (auto* rideable = ksys::act::acc::getHorseOptions(accessor)) {
                if ((rideable->getProcLink().mRideState & 0xff) == 1 ||
                    rideable->getProcLink().mAppliedRideState == 1) {
                    can_target = false;
                }
            }

            sead::Vector3f nav_mesh_pos;
            if (!isNavMeshFaceTraversableAtPos(3.0f, 0, getNavMeshCharacter(), &nav_mesh_pos)) {
                addRestrictedTarget(link, 5);
                break;
            }

            if (!can_target)
                break;
            accepted = true;
            break;
        }
        case 4: {
            if (ksys::act::isActorLodFar(accessor))
                break;
            if (accessor.getName().findIndex("Animal") == -1)
                break;
            accepted = true;
            break;
        }
        default:
            break;
        }

        if (!accepted)
            continue;

        bool select = false;
        bool stop = false;
        if (!best_source || (best_is_restricted && !is_restricted)) {
            select = true;
        } else {
            switch (priority) {
            case 0:
                select = true;
                stop = true;
                break;
            case 1:
                select = source->getTerrorLevel() > best_source->getTerrorLevel();
                break;
            case 2:
                select = source->getTerrorLevel() < best_source->getTerrorLevel();
                break;
            case 3:
                select = source->getDistance() < best_source->getDistance();
                break;
            case 4:
                select = source->getDistance() > best_source->getDistance();
                break;
            default:
                break;
            }
        }

        if (select) {
            ksys::act::ActorLinkConstDataAccess check_accessor;
            if (ksys::act::acquireActor(link, &check_accessor)) {
                best_is_restricted = findRestrictedTargetIndex(check_accessor.getId()) != -1;
            }
            best_source = source;
        }

        if (stop)
            break;
    }

    if (!best_source)
        return false;

    ksys::act::BaseProcLink* best_link = &best_source->getTargetLink();
    if (!best_link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess best_accessor;
    if (!ksys::act::acquireActor(best_link, &best_accessor))
        return false;

    resetTimer(5);

    ksys::act::BaseProcLink* previous_target = &getTargetInfo().mTargetLink;
    bool send_messages = true;
    if (previous_target->hasProc()) {
        if (best_link->operator==(*previous_target)) {
            send_messages = false;
        } else if ((search_type | 2) == 3) {
            mClearTargetMessageSender.sendMessageToProcLink(previous_target, false);
        }
    }

    if (send_messages) {
        if ((search_type | 2) == 3)
            mSetTargetMessageSender.sendMessageToAccessor(best_accessor, false);
        const sead::Matrix34f* mtx = &best_accessor.getActorMtx();
        const sead::Vector3f* pos = ksys::act::acc::getPosition2(best_accessor);
        setTargetInfoMaybe(&getTargetInfo(), best_link, mtx, pos);
    }

    mSearchType = search_type;
    return true;
}

}  // namespace uking::act
