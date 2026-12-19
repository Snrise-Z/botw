#include "Game/AutoPlacement/AutoPlacement.h"
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>
#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "Game/AutoPlacement/AutoPlacementUtil.h"
#include "Game/RadarMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking {

AutoPlacement::AutoPlacement() = default;
AutoPlacement::~AutoPlacement() = default;

bool AutoPlacement::init(sead::Heap* heap, u8 near_flag, s32 max_spawn_infos, s32 max_object_refs) {
    mNearFlag = near_flag;

    if (!mSpawnInfo.tryAllocBuffer(max_spawn_infos, heap))
        return false;

    if (max_object_refs > 0 && !mObjectRefs.tryAllocBuffer(max_object_refs, heap))
        return false;
    return true;
}

u32 AutoPlacement::isCellNear(u32 cell_x, u32 cell_y) {
    auto calc = [](u32 x, u32 y, u32 a, u32 b) { return (1 - a + x < 3) & (1 - b + y < 3); };
    return calc(mCellX, mCellY, cell_x, cell_y);
}

void ActorSpawnInfo::calcSpawnLocations() {
    auto* mgr = ksys::act::InfoData::instance();
    al::ByamlIter iter;

    using namespace ksys::act::tags;

    spawn_location.makeAllZero();
    if (mgr == nullptr || !mgr->getActorIter(&iter, name.cstr()))
        return;

    if (mgr->hasTag(iter, CheckBirdSafetyArea))
        spawn_location.set(SpawnLocation::CheckBirdSafetyArea);
    if (mgr->hasTag(iter, IsSnowBall))
        spawn_location.set(SpawnLocation::IsSnowBall);

    if (mgr->hasTag(iter, CreateFromTrunkOrGlowStoneLocator))
        spawn_location.set(SpawnLocation::TrunkOrGlowStoneLocator);
    else if (mgr->hasTag(iter, CreateFromTrunkLocator))
        spawn_location.set(SpawnLocation::CreateFromTrunkLocator);
    else if (mgr->hasTag(iter, CreateFromTrunkLocatorRandom))
        spawn_location.set(SpawnLocation::TrunkLocatorRandom);
    else if (mgr->hasTag(iter, CreateFromBranchLocator))
        spawn_location.set(SpawnLocation::CreateFromBranchLocator);
    else if (mgr->hasTag(iter, CreateFromBranchLocatorRandom))
        spawn_location.set(SpawnLocation::BranchLocatorRandom);
    else if (mgr->hasTag(iter, CreateFromOnTreeLocator))
        spawn_location.set(SpawnLocation::OnTreeLocator);
    else if (mgr->hasTag(iter, CreateFromOnTreeLocatorRandom))
        spawn_location.set(SpawnLocation::OnTreeLocatorRandom);
}

void AutoPlacement::setSpawnInfo(const sead::SafeString& name, s32 count) {
    reset(false);
    ActorSpawnInfo* info = &mSpawnInfo[0];
    auto* flow = AutoPlacementFlowMgr::instance()->getFlow(name, mNearFlag == 0xff);
    if (flow != nullptr) {
        info->name = name;
        info->flow = flow;
        info->mNumSpawned = 0;
        s32 value = std::min(count, 255);
        info->mMaxSpawns = value;
        info->mMaxAttempts = value * 30;
        info->mNumAttempts = 0;
        info->calcSpawnLocations();
        mNumSpawnInfo = 1;
        mState = 0;
    } else {
        mNumSpawnInfo = 0;
    }
}

void AutoPlacement::clearSpawnInfo() {
    reset(false);
    mState = 2;
}

ksys::eco::AreaItemType sPlacementItemTypesData[] = {
    ksys::eco::AreaItemType::Enemy,  ksys::eco::AreaItemType::Animal,
    ksys::eco::AreaItemType::Insect, ksys::eco::AreaItemType::Fish,
    ksys::eco::AreaItemType::Bird,   ksys::eco::AreaItemType::AutoPlacementMaterial,
};
sead::Buffer<ksys::eco::AreaItemType> sPlacementItemTypes{sPlacementItemTypesData};

// NON_MATCHING: the frame layout differs and the placement item type table is loaded as if it
// had a different member order, so the item set count is reloaded on every loop iteration instead
// of being kept in a callee-saved variable; the values and control flow are identical.
bool AutoPlacement::isAreaItemAvailable(const sead::SafeString& name, u32 placement_type,
                                        const sead::Vector3f& pos) {
    if (mNearFlag == 0xFE)
        return true;

    auto* eco = ksys::eco::Ecosystem::instance();
    if (eco == nullptr)
        return false;

    s32 area = eco->getFieldMapArea(pos.x, pos.z);
    if (area < 0)
        return false;

    ksys::eco::AreaItemSet item_set;
    eco->getAreaItems(area, sPlacementItemTypes[placement_type], &item_set);

    for (int i = 0; i < item_set.count; ++i) {
        const auto& item = item_set.items[i];
        if (item.num > 0.0f && name == item.name)
            return true;
    }
    return false;
}

// NON_MATCHING: blocked by raycast
bool PlacementThing::invoke() {
    auto lock = sead::makeScopedLock(mCS);

    if (AutoPlacementMgr::instance()->auto9())
        return true;

    if (mRaycast == nullptr || mState != State::Initialized)
        return false;

    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityGround);
    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityAirWall);
    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mRaycast->enableLayer(ksys::phys::ContactLayer::EntityTree);

    if (mbSweepSearch) {
        sead::Vector3f v1 = mVec1 + sead::Vector3f{0, 4, 30};
        sead::Vector3f v2 = mVec1 - sead::Vector3f{0, 4, 30};
        mRaycast->setStartAndEnd(v1, v2);
    } else {
        sead::Vector3f v1{mVec1.x, 2000.0f, mVec1.z};
        sead::Vector3f v2{mVec1.x, -100.0f, mVec1.z};
        mRaycast->setStartAndEnd(v1, v2);
        mRaycast->setCallback(&mDelegate);
    }

    mState = State::LayersDone;
    return true;
}

bool AutoPlacement::shouldSkipGroup(PlacementGroup* grp, bool check_exposure) {
    if (grp->mSpawnType == 0xFF)
        return false;
    if (grp->mObjectRefIndex == -1)
        return false;

    auto* object = mObjectRefs[grp->mObjectRefIndex].obj;
    if (object == nullptr)
        return false;

    if (object->shouldSkipSpawn()) {
        return true;
    }

    if (object->getProc() == nullptr &&
        object->getFlags0().isOn(ksys::map::Object::Flag0::ActorSpawned))
        return true;

    if (grp->mSpawnType != 2)
        return false;

    if (check_exposure && !ksys::world::WeatherMgr::isExposureZero())
        return true;
    return false;
}

// NON_MATCHING: the return true of the last check is emitted as a separate block at the end of the
// function instead of inline next to the branch; the values and control flow are identical.
bool AutoPlacement::canSpawnEntry(ActorSpawnInfo* info, const sead::Vector3f& pos) {
    auto* mgr = AutoPlacementMgr::instance();
    u32 placement_type = info->flow->placement_type;
    if (mgr->auto0(pos, placement_type)) {
        if (mNearFlag != 0xFF) {
            return false;
        }
        if (info->name.findIndex("Enemy_Dragon") == -1) {
            return false;
        }
    }

    if ((mNearFlag != 0xFF && mgr->auto11(pos)) ||
        (!isAreaItemAvailable(info->name, placement_type, pos))) {
        return false;
    }

    if (mNearFlag < 0xFE) {
        if (AutoPlacementMgr::instance()->auto2(info->name, pos))
            return false;
    }
    return true;
}

void AutoPlacement::setSpawnCounts(u8 spawn_count, u8 equip_weapon_count) {
    if (mNearFlag != 0xFF)
        return;
    if (mGroupIdx < 0)
        return;

    auto& grp = mGroups[mGroupIdx];
    if (!grp.mNumSpawned) {
        grp.mSpawnCount = spawn_count;
        grp.mEquipWeaponActorCount = equip_weapon_count;
    }
}

void AutoPlacement::incrementGroup() {
    if (mGroupIdx < 0)
        return;
    mGroupIdx++;
}

// NON_MATCHING: the temporary spawn location argument is placed at a different stack slot; the
// values and control flow are identical.
s32 AutoPlacement::placeGroup(AutoPlacementFlowRes* res) {
    if (mGroupIdx < 0) {
        return -1;
    }

    mActiveThing = &mThing2;
    mWaitFrames = 0;
    mItemUse = 0xFF;

    auto& grp = mGroups[mGroupIdx];
    if (grp.mUnitName.isEmpty()) {
        return -1;
    }

    mCurrentName = sead::SafeString::cEmptyString;
    u16 tmp = 0;
    res->start(this, grp.mUnitName.cstr(), &tmp);
    if (!mbEntryMatched)
        return -1;
    mbEntryMatched = 0;

    return mGroupIdx;
}

s32 AutoPlacement::getCurrentPlacementType() {
    if (mGroupIdx < 0) {
        return -1;
    }
    return mGroups[mGroupIdx].mPlacementType;
}

void AutoPlacement::stepAllRaycasts() {
    mThing1.stepRaycast();
    mThing2.stepRaycast();
    mThing3.stepRaycast();
}

// NON_MATCHING: instruction scheduling and tail merging of the shared state update differ
bool PlacementThing::stepGroundAndWaterRay() {
    auto lock = sead::makeScopedLock(mCS);

    if (AutoPlacementMgr::instance()->auto9() || mRaycast == nullptr ||
        mState != State::RaycastDone) {
        mbHit = mbSweepSearch;
        return true;
    }

    if (!mRaycast->isCasted())
        return false;

    if (mbSweepSearch) {
        if (mRaycast->hasHit()) {
            mbHit = 1;
            mState = State::PlacementDone;
            return true;
        }

        if (++mSweepStep == 8) {
            mState = State::PlacementDone;
            return true;
        }

        const u32 angle = (0xffffffffu / 8) * mSweepStep;
        f32 sin;
        f32 cos;
        sead::Mathf::sinCosIdx(&sin, &cos, angle);
        sin *= 30.0f;
        cos *= 30.0f;

        mRaycast->reset();
        sead::Vector3f start{mVec1.x + sin, mVec1.y + 4.0f, mVec1.z + cos};
        sead::Vector3f end{mVec1.x - sin, mVec1.y - 4.0f, mVec1.z - cos};
        mRaycast->setStartAndEnd(start, end);
        mState = State::LayersDone;
        return false;
    }

    if (mRaycast->hasHit() && !mHitTree) {
        if (mRaycast->isLayerEnabled(ksys::phys::ContactLayer::EntityWater)) {
            sead::Vector3f hit;
            mRaycast->getHitPosition(&hit);
            mMask2 = mRaycast->getMaterialMask();
            mWaterQuery = hit.y - mQueryVec.y;
            mState = State::PlacementDone;
            return true;
        }

        if (mHitAirWallHorse && mRaycast->getGroundHit() == ksys::phys::GroundHit::Animal) {
            sead::Vector3f hit;
            mRaycast->getHitPosition(&hit);
            sead::Vector3f end = mRaycast->getEnd();
            mRaycast->reset();
            mRaycast->setStartAndEnd(hit, end);
            mRaycast->setGroundHit(ksys::phys::GroundHit::HitAll);
            mState = State::LayersDone;
            return false;
        }

        mbHit = 1;
        mRaycast->getHitPosition(&mQueryVec);
        mRaycast->getHitNormal(&mHitNormal);
        mMask1 = mRaycast->getMaterialMask();
        mRaycast->reset();
        mRaycast->enableLayer(ksys::phys::ContactLayer::EntityWater);

        sead::Vector3f start{mQueryVec.x, 1000.0f, mQueryVec.z};
        mRaycast->setStartAndEnd(start, mQueryVec);
        mState = State::LayersDone;
        return false;
    }

    if (mbHit == 0)
        mQueryVec = mRaycast->getStart();
    mState = State::PlacementDone;
    return true;
}

void PlacementThing::stepRaycast() {
    auto lock = sead::makeScopedLock(mCS);

    if (AutoPlacementMgr::instance()->auto9()) {
        if (mRaycast != nullptr) {
            mRaycast->release();
            mRaycast = nullptr;
        }
        mState = State::Invalid;
        mbHit = mbSweepSearch;
        return;
    }

    State next;

    switch (mState) {
    case State::Uninitialized:
        mRaycast =
            ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::Animal);
        next = mRaycast != nullptr ? State::Initialized : State::Invalid;
        break;
    case State::LayersDone:
        mRaycast->submitRequest(ksys::phys::ContactLayerType::Entity);
        next = State::RaycastDone;
        break;
    case State::PlacementDone:
        if (mRaycast != nullptr) {
            mRaycast->release();
            next = State::Invalid;
            mRaycast = nullptr;
        } else {
            next = State::Invalid;
        }
        break;
    default:
        return;
    }
    mState = next;
}

void PlacementThing::onRaycastHit(ksys::phys::RigidBody* rb) {
    if (rb == nullptr)
        return;

    if (rb->getContactLayer() == ksys::phys::ContactLayer::EntityTree)
        mHitTree = 1;

    auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(rb->getUserTag());
    if (tag == nullptr)
        return;

    auto* actor = tag->getActor();
    if (actor == nullptr)
        return;

    mHitTree |= ksys::act::hasTag(actor, ksys::act::tags::Tree) ||
                ksys::act::hasTag(actor, ksys::act::tags::AutoPlacementForbidCreate);

    mHitAirWallHorse |= actor->getName() == "AirWallHorse";
}

const char* PlacementThing::getCurrentGroundMat() const {
    if (mWaterQuery > 0.0f) {
        return mMask2.getMaterialName();
    } else {
        return mMask1.getMaterialName();
    }
}

const char* PlacementThing::getCurrentWaterSubMat() const {
    if (mWaterQuery > 0.0f) {
        return mMask2.getSubMaterialName();
    } else {
        return mMask1.getSubMaterialName();
    }
}

bool AutoPlacement::hasNearbyPlacedActorWithNameInGroup(const sead::SafeString& name,
                                                        const sead::Vector3f& pos, f32& distance) {
    for (s32 i = 0; i < mNumGroups; ++i) {
        PlacementGroup& grp = mGroups[i];
        if (!grp.mActive)
            continue;

        if (name == grp.mUnitName) {
            if (distance <= 0.0f) {
                distance = grp.mTraverseDist * 2.0f + 1.0f;
                if (grp.mFlags & 4)
                    distance *= 0.5f;
                distance *= distance;
            }

            const f32 dx = pos.x - grp.mPosition.x;
            const f32 dz = pos.z - grp.mPosition.z;
            if (dx * dx + dz * dz < distance)
                return true;
        }
    }
    return false;
}

// NON_MATCHING: the mimicry bit test is reduced to a bitfield extract plus compare instead of a
// xor plus single-bit test, which shifts the layout of the following checks; the values and
// control flow are identical.
bool AutoPlacement::doesCurrentEntryMatchRequest(const sead::SafeString& name, s32 min_count,
                                                 s32 max_count, s32 placement_type, bool mimicry) {
    if (mGroupIdx < 0)
        return false;

    PlacementGroup& grp = mGroups[mGroupIdx];
    if (!grp.mActive)
        return false;
    if (!(name == grp.mUnitName))
        return false;
    if (grp.mPlacementType != placement_type)
        return false;
    if ((((grp.mFlags & 2) >> 1) ^ static_cast<u32>(mimicry)) != 0)
        return false;

    if (mNearFlag > 0xFD)
        return true;

    const f32 dx = mActiveThing->getQueryVec().x - grp.mPosition.x;
    const f32 dz = mActiveThing->getQueryVec().z - grp.mPosition.z;
    if (dx * dx + dz * dz > grp.mGroupRadius * grp.mGroupRadius)
        return false;

    if (grp.mSpawnCount >= min_count && grp.mSpawnCount <= max_count)
        return true;

    if (grp.mSpawnType == 0xFF)
        return false;
    return true;
}

// NON_MATCHING: the round-robin cursor update is narrowed with the byte mask on the other operand
// and register allocation and instruction scheduling differ; the values and control flow are
// identical.
bool AutoPlacement::stepRandomPosRaycast(const sead::Vector3f* pos) {
    if (mThing1.mState == PlacementThing::State::Invalid) {
        sead::Vector3f random_pos;
        if (pos == nullptr) {
            random_pos.x =
                (static_cast<f32>(mCellX) + sead::GlobalRandom::instance()->getF32()) * 200.0f -
                5000.0f;
            random_pos.y = 0.0f;
            random_pos.z =
                (static_cast<f32>(mCellY) + sead::GlobalRandom::instance()->getF32()) * 200.0f -
                4000.0f;
            pos = &random_pos;
        }

        ActorSpawnInfo* info = getNextSpawnableEntry();
        if (info != nullptr) {
            if (!ksys::map::PlacementMgr::instance()->isStaticCompoundReady(pos, false))
                return false;

            if (!canSpawnEntry(info, *pos)) {
                info->mNumAttempts++;
                return false;
            }

            auto lock = sead::makeScopedLock(mThing1.mCS);
            if (AutoPlacementMgr::instance()->auto9())
                return false;

            if (mThing1.mState == PlacementThing::State::Invalid) {
                mThing1.mbHit = 0;
                mThing1.mWaterQuery = -1.0f;
                mThing1.mUnderwater = 0;
                mThing1.mHitTree = 0;
                mThing1.mHitAirWallHorse = 0;
                mThing1.mState = PlacementThing::State::Uninitialized;
                mThing1.mVec1 = *pos;
                mThing1.mSweepStep = 0;
            } else if (mThing1.mState != PlacementThing::State::PlacementDone) {
                mThing1.mState = PlacementThing::State::PlacementDone;
            }
            return false;
        }

        mState = 2;
        return false;
    }

    if (mThing1.mState == PlacementThing::State::RaycastDone) {
        if (!mThing1.stepGroundAndWaterRay())
            return false;
        if (mThing1.mHitTree == 0)
            return mThing1.mbHit != 0;

        ActorSpawnInfo* info = getNextSpawnableEntry();
        if (info != nullptr)
            info->mNumAttempts++;
        return false;
    }

    if (mThing1.mState == PlacementThing::State::Initialized)
        mThing1.invoke();
    return false;
}

// NON_MATCHING: register allocation and instruction scheduling differ, and the compound "placement
// type is 1 and the air wall horse flag is clear" test is short-circuited with a branch instead of
// a conditional compare; the values and control flow are identical.
void AutoPlacement::startFlowForNextEntry() {
    ActorSpawnInfo* first = &mSpawnInfo[mSpawnInfoIdx];
    mActiveThing = &mThing1;

    if (first->flow->placement_type == 1 && mThing1.mHitAirWallHorse == 0) {
        mSpawnLocatorIdx = 0xFFFF;
        mSpawnUnitIdx = 0xFF;
        mItemUse = 0xFF;

        const u16 num_groups = mNumGroups;
        first->flow->start(this, first->name.cstr(), &first->spawn_location.getStorage());
        if (static_cast<u16>(mNumGroups) != num_groups) {
            first->mNumSpawned++;
            first->mNumAttempts++;
            return;
        }
    }

    for (s32 i = 0; i < mNumSpawnInfo; ++i) {
        ActorSpawnInfo* info = getNextSpawnableEntry();
        if (info == nullptr || info == first)
            break;

        info->mNumAttempts++;
        if (!canSpawnEntry(info, mThing1.getQueryVec()))
            continue;
        if (mThing1.mHitAirWallHorse && info->flow->placement_type == 1)
            continue;

        mSpawnLocatorIdx = 0xFFFF;
        mSpawnUnitIdx = 0xFF;
        mItemUse = 0xFF;

        const u16 num_groups = mNumGroups;
        info->flow->start(this, info->name.cstr(), &info->spawn_location.getStorage());
        if (static_cast<u16>(mNumGroups) != num_groups) {
            info->mNumSpawned++;
            break;
        }
    }

    first->mNumAttempts++;
}

// NON_MATCHING: the identity matrix used when no locator transform was found is copied with a call
// instead of being inlined as vector loads, and register allocation and instruction scheduling
// differ; the values and control flow are identical.
void AutoPlacement::addSpawnRequest(AutoPlacementFlowRes* res, s32 spawn_count,
                                    s32 equip_weapon_count, const sead::SafeString& ride_list,
                                    bool mimicry, f32 group_radius, f32 offset_pos_y) {
    if (mNumGroups > 0xFF)
        return;

    const s32 res_idx = res->idx;
    sead::Matrix34f matrix = sead::Matrix34f::ident;
    s32 object_ref_idx = -1;

    if (res->spawn_location & 1) {
        {
            auto lock = sead::makeScopedLock(mThing3.mCS);
            if (AutoPlacementMgr::instance()->auto9())
                return;
            if (mThing3.mState != PlacementThing::State::Invalid) {
                if (mThing3.mState != PlacementThing::State::PlacementDone)
                    mThing3.mState = PlacementThing::State::PlacementDone;
                return;
            }

            mThing3.mbHit = 0;
            mThing3.mWaterQuery = -1.0f;
            mThing3.mUnderwater = 0;
            mThing3.mHitTree = 0;
            mThing3.mHitAirWallHorse = 0;
            mThing3.mVec1 = mActiveThing->getQueryVec();
            mThing3.mState = PlacementThing::State::Uninitialized;
            mThing3.mSweepStep = 0;
        }

        const sead::TickSpan sleep_span = sead::TickSpan::makeFromMilliSeconds(1);
        while (mThing3.mState != PlacementThing::State::Invalid &&
               mThing3.mState != PlacementThing::State::PlacementDone) {
            if (mThing3.mState == PlacementThing::State::RaycastDone) {
                if (mThing3.stepGroundAndWaterRay() && mThing3.mbHit && !mThing3.mHitTree)
                    return;
            } else if (mThing3.mState == PlacementThing::State::Initialized) {
                mThing3.invoke();
            }
            sead::Thread::sleep(sleep_span);
        }

        if (mThing3.mbHit && !mThing3.mHitTree)
            return;
    }

    s32 spawn_type;
    bool found_transform = false;
    if (res->spawn_location & 2) {
        spawn_type = sead::GlobalRandom::instance()->getF32() < 0.5f ? 0 : 2;
    } else if (res->spawn_location & 4) {
        spawn_type = 0;
    } else if (sead::GlobalRandom::instance()->getF32() < 0.5f && (res->spawn_location & 8)) {
        spawn_type = 0;
    } else if (res->spawn_location & 0x10) {
        spawn_type = 1;
    } else if (sead::GlobalRandom::instance()->getF32() < 0.5f && (res->spawn_location & 0x20)) {
        spawn_type = 1;
    } else if (res->spawn_location & 0x40) {
        spawn_type = 3;
    } else if (sead::GlobalRandom::instance()->getF32() < 0.5f && (res->spawn_location & 0x80)) {
        spawn_type = 3;
    } else {
        spawn_type = -1;
    }

    if (spawn_type != -1) {
        if (mNearFlag > 0xFD)
            return;

        if (!findLocatorSpawnTransform(res->unit_name, &matrix, &object_ref_idx, spawn_type,
                                       res_idx))
            return;
        found_transform = true;
    }

    auto lock = sead::makeScopedLock(mCS);

    PlacementGroup& grp = mGroups[mNumGroups];
    mNumGroups++;
    grp.mActive = 1;
    grp.mUnitName = res->unit_name;
    grp.mPosition = mActiveThing->getQueryVec();

    if (found_transform) {
        grp.mMatrix = matrix;
        grp.mSpawnCount = std::max(spawn_count, 1);
    } else {
        grp.mMatrix.makeIdentity();
        grp.mMatrix.setTranslation(grp.mPosition);
        grp.mSpawnCount = spawn_count;
    }

    if (mNearFlag == 0xFE)
        grp.mSpawnCount = std::max(spawn_count, 1);

    grp.mSpawnLocatorIdx = mSpawnLocatorIdx;
    grp.mSpawnUnitIdx = mSpawnUnitIdx;
    grp.mPlacementType = static_cast<u8>(res_idx);
    grp.mItemUseIdx = -1;

    if (mNearFlag != 0xFF &&
        AutoPlacementMgr::instance()->getFlowResourcePlacementType(res_idx, false) == 0) {
        ksys::eco::AreaItemSet item_set;
        ksys::eco::AreaItem* item = findEcoAreaItemAtPos(&item_set, grp.mPosition, res->unit_name);
        grp.mItemUseIdx = pickRandomWeightedEntryByItemUse(item, mItemUse);
    }

    grp.mObjectRefIndex = static_cast<s16>(object_ref_idx);
    grp.mGroupRadius = group_radius;
    grp.mOffsetPosY = offset_pos_y;
    grp.mRideList = ride_list;
    grp.mSpawnType = static_cast<u8>(spawn_type);
    grp.mFlags = 0;

    f32 traverse_dist;
    if (res->unit_name.isEmpty()) {
        grp.mTraverseDistPlus100 = 0.0f;
        traverse_dist = 0.0f;
    } else {
        grp.mTraverseDistPlus100 = ksys::map::getActorTraverseDistPlus100(res->unit_name, 1.0f);
        traverse_dist = ksys::map::getActorTraverseDist(res->unit_name, 1.0f);
    }
    grp.mTraverseDist = traverse_dist;

    if (mNearFlag == 0xFF && sead::GlobalRandom::instance()->getF32() < 0.5f)
        grp.mFlags |= 1;
    if (mimicry)
        grp.mFlags |= 2;
    if (res->spawn_location & 0x100)
        grp.mFlags |= 4;

    grp.mCellX = mCellX;
    grp.mCellY = mCellY;
    grp.mEquipWeaponActorCount = static_cast<u8>(equip_weapon_count);
    grp.mNumDead = 0;
    grp.mNumSpawned = 0;
}

// NON_MATCHING: purely codegen differences. Which argument pointers are kept in registers for the
// whole function differs (one of them is kept on the stack instead), and the group address is
// recomputed from the group index after the two string assignments, which the original does not.
// The spawn position is always handed to setTranslation here, while the original only rewrites
// the matrix translation when the group has no locator; in the other case the value written is
// the translation that was already copied from the group matrix, so the result is identical.
bool AutoPlacement::getActorToSpawn(sead::SafeString& name, sead::Matrix34f& mtx,
                                    sead::SafeString& unit_name, s32& locator_type,
                                    s32& equip_limit, bool& near_create, s32& spawn_count,
                                    bool& is_mimicry, s32& equip_index) {
    if (mGroupIdx < 0)
        return false;

    PlacementGroup& grp = mGroups[mGroupIdx];

    name = grp.mUnitName;
    unit_name = grp.mRideList;
    // A spawn type of -1 means that the group has no locator, so it is reported as signed.
    locator_type = static_cast<s8>(grp.mSpawnType);
    mtx = grp.mMatrix;
    is_mimicry = (grp.mFlags >> 1) & 1;
    equip_index = grp.mItemUseIdx;

    if (mNearFlag == 0xFF) {
        near_create = (grp.mFlags & 1) != 0;
        equip_limit = static_cast<s8>(grp.mEquipWeaponActorCount);
        spawn_count = grp.mSpawnCount - grp.mNumSpawned;
    } else {
        near_create = false;
        equip_limit = -1;
        spawn_count = 1;
    }

    sead::Vector3f spawn_pos = grp.mMatrix.getTranslation();
    if (grp.mSpawnType == 0xFF) {
        f32 y = mThing2.mQueryVec.y;
        if (mThing2.mUnderwater)
            y += mThing2.mWaterQuery;
        y += grp.mOffsetPosY;
        spawn_pos.x = mThing2.mQueryVec.x;
        spawn_pos.y = sead::Mathf::max(mThing2.mQueryVec.y, y);
        spawn_pos.z = mThing2.mQueryVec.z;
    }
    mtx.setTranslation(spawn_pos);

    return true;
}

// NON_MATCHING: purely codegen differences. The group index wrap-around is computed as a select
// of zero instead of a subtraction of the group count, the spawn count is loaded later in the
// loop body, and register allocation and instruction scheduling differ in both copies of the
// loop; the values and control flow are identical.
s32 AutoPlacement::selectNextSpawnableGroup(const sead::Vector3f& pos) {
    if (mNumGroups < 1)
        return -1;

    s32 idx = sead::Mathi::max(mGroupIdx, 0);
    // While this event flag is set, groups of placement type 2, 3 and 5 are not spawned.
    const bool check_placement_type =
        (ksys::act::ActorSystem::instance()->getEventFlags() & 2) != 0;

    for (s32 i = 0; i < mNumGroups; ++i, ++idx) {
        if (idx == mNumGroups)
            idx = 0;

        PlacementGroup& grp = mGroups[idx];

        if (check_placement_type) {
            const s32 placement_type = AutoPlacementMgr::instance()->getFlowResourcePlacementType(
                grp.mPlacementType, mNearFlag == 0xFF);
            switch (placement_type) {
            case 2:
            case 3:
            case 5:
                continue;
            default:
                break;
            }
        }

        f32 dist = 0.0f;
        if (mNearFlag != 0xFF) {
            const sead::Vector3f grp_pos = grp.mMatrix.getTranslation();
            const f32 dx = grp_pos.x - pos.x;
            const f32 dz = grp_pos.z - pos.z;
            dist = dx * dx + dz * dz;
        }

        if (grp.mActive && grp.mNumSpawned < grp.mSpawnCount &&
            canSpawnAutoPlacementEntry(this, &grp, dist, false))
            return idx;
    }

    return -1;
}

// NON_MATCHING: purely codegen differences. The spawn thing state is tested in a different order
// inside the state checks, the "group index is valid" test is emitted as a comparison instead of
// a branch, and register allocation, stack slot placement and instruction scheduling differ
// throughout; the values and control flow are identical.
bool AutoPlacement::stepSpawnState() {
    if (mThing2.mState == PlacementThing::State::Invalid) {
        const sead::Vector3f& cell = AutoPlacementMgr::instance()->getCell();
        const s32 group_idx = selectNextSpawnableGroup(cell);
        if (group_idx < 0) {
            mGroupIdx = -1;
            return false;
        }
        mGroupIdx = group_idx;

        PlacementGroup& grp = mGroups[group_idx];
        if (mNearFlag == 0xFF)
            grp.mPosition = cell;

        sead::Vector3f pos = grp.mPosition;
        if (mNearFlag != 0xFF && grp.mGroupRadius > 0.0f && grp.mNumSpawned != 0) {
            const u32 angle = sead::GlobalRandom::instance()->getU32();
            f32 sin;
            f32 cos;
            sead::Mathf::sinCosIdx(&sin, &cos, angle);
            const f32 scale =
                grp.mGroupRadius * (sead::GlobalRandom::instance()->getF32() * 0.5f + 0.5f);
            pos.x += sin * scale;
            pos.z += cos * scale;
        }

        const s32 placement_type = AutoPlacementMgr::instance()->getFlowResourcePlacementType(
            grp.mPlacementType, mNearFlag == 0xFF);
        if (AutoPlacementMgr::instance()->isPosInNonAutoPlacementArea(pos, placement_type)) {
            if (mNearFlag != 0xFF || grp.mUnitName.findIndex("Enemy_Dragon") == -1) {
                incrementGroup();
                return false;
            }
        }

        if (mNearFlag != 0xFF && AutoPlacementMgr::instance()->isGridCellBitSetAtPos(pos)) {
            incrementGroup();
            return false;
        }

        if (!isAreaItemAvailable(grp.mUnitName, placement_type, pos)) {
            incrementGroup();
            return false;
        }

        if (!ksys::map::PlacementMgr::instance()->isStaticCompoundReady(&pos, false)) {
            incrementGroup();
            return false;
        }

        {
            auto lock = sead::makeScopedLock(mThing2.mCS);
            if (AutoPlacementMgr::instance()->auto9())
                return false;

            if (mThing2.mState == PlacementThing::State::Invalid) {
                mThing2.mbHit = 0;
                mThing2.mWaterQuery = -1.0f;
                mThing2.mUnderwater = 0;
                mThing2.mHitTree = 0;
                mThing2.mHitAirWallHorse = 0;
                mThing2.mState = PlacementThing::State::Uninitialized;
                mThing2.mVec1 = pos;
                mThing2.mSweepStep = 0;
            } else if (mThing2.mState != PlacementThing::State::PlacementDone) {
                mThing2.mState = PlacementThing::State::PlacementDone;
            }
        }

        return false;
    }

    if (mThing2.mState == PlacementThing::State::RaycastDone) {
        if (!mThing2.stepGroundAndWaterRay())
            return false;

        // A group of placement type 1 must not spawn when the raycast hit an AirWallHorse.
        if (mThing2.mHitAirWallHorse && mGroupIdx >= 0 &&
            AutoPlacementMgr::instance()->getFlowResourcePlacementType(
                mGroups[mGroupIdx].mPlacementType, mNearFlag == 0xFF) == 1) {
            incrementGroup();
            return false;
        }

        if (mThing2.mbHit && !mThing2.mHitTree) {
            if (mGroupIdx < 0)
                return false;
            return true;
        }

        incrementGroup();
        return false;
    }

    if (mThing2.mState == PlacementThing::State::Initialized)
        mThing2.invoke();
    return false;
}

// NON_MATCHING: purely codegen differences. The radar manager singleton address is loaded inside
// the loop instead of being hoisted before it, and register allocation, stack slot placement and
// instruction scheduling differ throughout (the components of the group position are kept in
// different kinds of registers); the values and control flow are identical.
PlacementGroup* AutoPlacement::findNearestSpawnableEntry(sead::Vector3f* out_pos, f32* out_distance,
                                                         const sead::SafeString& name,
                                                         const sead::Vector3f& pos) {
    auto lock = sead::makeScopedLock(mCS);

    PlacementGroup* result = nullptr;
    if (mNumGroups < 1)
        return result;

    for (s32 i = 0; i < mNumGroups; ++i) {
        auto* radar = RadarMgr::instance();
        if (radar->isPaused() || radar->hasSearchTarget())
            return nullptr;

        PlacementGroup& grp = mGroups[i];
        if (grp.mNumDead == grp.mSpawnCount)
            continue;

        if (AutoPlacementMgr::instance()->isSpawnTypeSuppressed(grp.mPlacementType, false))
            return nullptr;

        bool matched = grp.mUnitName == name;
        if (!matched && grp.mItemUseIdx != -1) {
            ksys::eco::AreaItemSet item_set;
            ksys::eco::AreaItem* item =
                findEcoAreaItemAtPos(&item_set, grp.mPosition, grp.mUnitName);
            sead::FixedSafeString<64> names[3];
            if (splitCommaSeparatedNames(names, item, grp.mItemUseIdx)) {
                auto* eco = ksys::eco::Ecosystem::instance();
                if (eco != nullptr) {
                    const auto* sensor = eco->getLevelSensor();
                    if (sensor != nullptr) {
                        for (s32 j = 0; j < 3; ++j) {
                            if (names[j].startsWith("Weapon")) {
                                const char* scaled_name = nullptr;
                                ksys::eco::WeaponModifier modifier;
                                if (sensor->scaleWeapon(names[j], ksys::eco::WeaponModifier::None,
                                                        &scaled_name, &modifier, nullptr))
                                    names[j].cutOffCopy(scaled_name);
                            }

                            if (names[j] == name) {
                                matched = true;
                                break;
                            }
                        }
                    }
                }
            }
        }

        if (!matched)
            continue;

        const sead::Vector3f trans = grp.mMatrix.getTranslation();
        const f32 dx = trans.x - pos.x;
        const f32 dy = trans.y - pos.y;
        const f32 dz = trans.z - pos.z;
        const f32 dist_sq = dx * dx + dy * dy + dz * dz;
        if (dist_sq < *out_distance && canSpawnAutoPlacementEntry(this, &grp, -1.0f, true)) {
            *out_distance = dist_sq;
            *out_pos = trans;
            result = &grp;
        }
    }

    return result;
}

}  // namespace uking
