#include "Game/AutoPlacement/AutoPlacement.h"
#include <math/seadMathCalcCommon.h>
#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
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

s32 AutoPlacement::placeGroup(AutoPlacementFlowRes* res) {
    if (mGroupIdx < 0) {
        return -1;
    }

    mThing2.mRaycast = mThing1.mRaycast;
    mWaitFrames = 0;
    mItemUse = 0xFF;

    auto& grp = mGroups[mGroupIdx];
    if (grp.mRideList.isEmpty()) {
        return -1;
    }

    mCurrentName = sead::SafeString::cEmptyString;
    int tmp = 0;
    res->start(this, grp.mUnitName, &tmp);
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

}  // namespace uking
