#include "KingSystem/Map/mapPlacementMap.h"
#include <prim/seadScopedLock.h>
#include <thread/seadReadWriteLock.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/Physics/System/physStaticCompound.h"
#include "KingSystem/Physics/System/physStaticCompoundRigidBodyGroup.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace ksys::map {

PlacementMap::PlacementMap() {
    mInitStatus = InitStatus::None;
    mParsedNumStaticObjs = 0xFFFFFFFF;
    mStaticMapLoaded = false;
    mStaticMapParsed = false;
    mNumStaticObjs = 0xFFFFFFFF;
    mMat = sead::Matrix34f::ident;
    mDistanceToCurrentMapUnit = 0;
    _0 = 0;
    mSkipLoadStaticMap = 0;
    mOpenWorldMapIdx = 0xFFFFFFFF;
    mIdx = 0;
    mMapKind = 0;
    mCol = 0;
    mRow = 0;
    mNumRoutes = 0;
    mP18 = nullptr;
    mMgr = nullptr;
    mPa = nullptr;
    mDynamicGroupIdx = 0xFFFFFFFF;
    mRes[0].mStatus = HkscRes::Status::Unloaded;
    mRes[1].mStatus = HkscRes::Status::Unloaded;
    mRes[2].mStatus = HkscRes::Status::Unloaded;
    mRes[3].mStatus = HkscRes::Status::Unloaded;
}

PlacementMap::~PlacementMap() {
    mRoutes.freeBuffer();
    for (auto& resource : mRes) {
        resource.cleanup();
    }
}
bool PlacementMap::clearStaticCompoundActorId(int idx) {
    const auto lock = sead::makeScopedLock(mCs);
    const auto& resource = mRes[idx].mRes.getResource();
    if (auto* sc = sead::DynamicCast<phys::StaticCompound>(resource)) {
        if (sc->isAnyRigidBodyAddedToWorld()) {
            return false;
        }
        mRes[idx].mRes.requestUnload();
    }

    for (int i = mParsedNumStaticObjs; i <= mNumStaticObjs; i++) {
        auto* obj = mPa->getStaticObj_2(i);
        if (getStaticCompoundIdFromPosition(*obj) == idx) {
            obj->setStaticCompoundActorId(-1);
        }
    }

    int gid = mDynamicGroupIdx;
    if (gid >= 0) {
        int num_objs = mPa->getNumObjs(gid);
        for (int i = 0; i < num_objs; i++) {
            auto* obj = mPa->getObj(gid, i);
            if (getStaticCompoundIdFromPosition(*obj) == idx) {
                obj->setStaticCompoundActorId(-1);
            }
        }
    }
    return true;
}

// NON_MATCHING: the operations are identical, but this build schedules the multiplication for the
// z cell centre before the index adjustment and assigns the operands to different registers.
bool PlacementMap::isPositionInStaticCompoundRange(int idx, f32 x, f32 z) {
    bool in_range = false;

    const f32 center_x = 1000 * mCol + 500 * (idx % 2) - 4750;
    if (sead::Mathf::abs(x - center_x) < 750.0f) {
        const f32 center_z = 1000 * mRow + 500 * (idx / 2) - 3750;
        in_range = sead::Mathf::abs(z - center_z) < 750.0f;
    }

    if (mMgr->isShrineOrDivineBeast())
        in_range = idx == 0;
    return in_range;
}

void PlacementMap::updateObjectCollisionAndId(int index, Object* obj) {
    if (PlacementMgr::instance()->isStaticCompoundRegistrationSkipped(obj)) {
        return;
    }
    if (getStaticCompoundIdFromPosition(*obj) != index) {
        return;
    }
    auto& rsrc = mRes[index];
    obj->setStaticCompoundActorId(-1);

    const auto lock = sead::makeScopedLock(mCs);

    auto* sc = sead::DynamicCast<phys::StaticCompound>(rsrc.mRes.getResource());
    if (!sc) {
        return;
    }
    u32 hash_id = obj->getHashId();
    int srt_hash = 0;
    obj->getMubinIter().tryGetParamIntByKey(&srt_hash, "SRTHash");
    int idx = sc->setMapObject(hash_id, static_cast<u32>(srt_hash), obj);
    obj->setStaticCompoundActorId(idx);
    if (obj->getStaticCompoundActorId() < 0) {
        return;
    }
    bool enabled = false;
    if (obj->shouldSkipSpawn() ||
        (obj->checkActorDataFlag(mPa, map::ActorData::Flag::MapConstPassive) &&
         obj->getFlags0().isOn(Object::Flag0::IgnoreStaticCompound))) {
        obj->resetFlags0(Object::Flag0::StaticCompoundInstanceEnabled);
        enabled = false;
    } else {
        obj->setFlags0(Object::Flag0::StaticCompoundInstanceEnabled);
        enabled = true;
    }
    sc->setInstanceEnabled(idx, enabled);
}

bool PlacementMap::parseStaticMap_(sead::Heap* heap, u8* data) {
    if (!mMubinPath.isEmpty()) {
        if (!mSkipLoadStaticMap) {
            parseMap_(heap, data, 0, mIdx);
        }
        mStaticMapLoaded = true;
        mStaticMapParsed = false;
        return true;
    }
    mStaticMapLoaded = true;
    return false;
}

// NON_MATCHING: identical logic and callees; the compiler allocates the stack frame 0x20 smaller
// and places the demo-mode/profile fast-skip block before the object allocation block, so the
// code differs in stack offsets and basic block ordering only.
void PlacementMap::parseMap_(sead::Heap* heap, u8* data, int group, u32 idx) {
    if (!data) {
        mStaticMubinRes.waitForReady();
        mStaticMubinRes.parseResource(nullptr);
        auto* resource = sead::DynamicCast<sead::DirectResource>(mStaticMubinRes.getResource());
        if (!resource)
            return;
        data = resource->getRawData();
    }

    MubinIter root(data);
    MubinIter objs;

    sead::Vector3f pos;
    root.tryGetParamFloatByKey(&pos.x, "LocationPosX");
    pos.y = 0;
    root.tryGetParamFloatByKey(&pos.z, "LocationPosZ");

    if (group == 0)
        mParsedNumStaticObjs = mPa->getNumStaticObjs();

    const s32 cDungeonIdx = mMubinPath.findIndex("CDungeon");

    sead::FixedSafeString<32> mapType;
    mMgr->getMapProperties()->getMapType(mapType);
    const bool isMainField = (mapType == "MainField");
    const bool isAocField = (mapType == "AocField");

    if (root.tryGetParamIterByKey(&objs, "Objs")) {
        for (s32 i = 0; i < objs.getSize(); ++i) {
            MubinIter obj;
            if (!objs.tryGetIterByIndex(&obj, i))
                continue;

            const char* unit_config_name;
            if (!obj.tryGetParamStringByKey(&unit_config_name, "UnitConfigName"))
                continue;

            if (mPa->mAreaMgr->parseAreas(unit_config_name, obj))
                continue;

            bool should_init;
            if (cDungeonIdx == -1) {
                should_init = !sead::SafeString(unit_config_name).startsWith("DgnMrgPrt_");
            } else if (PlacementMgr::instance() &&
                       !PlacementMgr::instance()->mFlags.isOn(PlacementMgr::MgrFlag::mDgnMerge)) {
                should_init = !sead::SafeString(unit_config_name).startsWith("DgnMrgPrt_");
            } else {
                should_init = !act::InfoData::instance()->hasTag(unit_config_name, 0x638d69dd);
            }

            if (isMainField && PlacementMgr::sFlags.isOn(PlacementMgr::MgrStaticFlags::DemoMode)) {
                SRT srt;
                srt.scale = sead::Vector3f::ones;
                srt.rotate = sead::Vector3f::zero;
                srt.translate = sead::Vector3f::zero;
                obj.getSRT(&srt);
                if (srt.translate.y < 150.0f) {
                    const char* profile;
                    act::InfoData::instance()->getActorProfile(&profile, unit_config_name);
                    const sead::SafeString profile_name(profile);
                    if (profile_name.findIndex("Npc") != -1 ||
                        profile_name.findIndex("NPC") != -1 ||
                        profile_name.findIndex("Enemy") != -1 ||
                        profile_name.findIndex("Horse") != -1) {
                        continue;
                    }
                }
            }

            if (!should_init)
                continue;

            Object* object = mPa->allocAndInitObj(group, mMgr, unit_config_name, &obj, mIdx, false);
            if (isAocField && object) {
                const sead::SafeString name(object->getUnitConfigNameFromByaml());
                if (act::hasAnyRevivalTag(name) &&
                    object->getRevivalGameDataFlagHash() != gdt::InvalidHandle &&
                    object->isRevivalGameDataFlagOn()) {
                    object->setRevivalFlagValue(false);
                }
            }
        }
    }

    if (group != 0)
        return;

    mPa->mAreaMgr->x();

    MubinIter rails;
    if (root.tryGetParamIterByKey(&rails, "Rails")) {
        s32 num_routes = 0;
        for (s32 i = 0; i < rails.getSize(); ++i) {
            MubinIter route;
            if (!rails.tryGetIterByIndex(&route, i))
                continue;

            const char* name;
            if (!route.tryGetParamStringByKey(&name, "UnitConfigName"))
                continue;

            if (sead::SafeString(name) == "Route")
                ++num_routes;
        }

        if (num_routes > 0)
            mRoutes.tryAllocBuffer(num_routes, heap);

        mNumRoutes = 0;
        for (s32 i = 0; i < rails.getSize(); ++i) {
            MubinIter route;
            if (!rails.tryGetIterByIndex(&route, i))
                continue;

            u32 hash = 0;
            if (!route.tryGetParamUIntByKey(&hash, "HashId"))
                continue;

            const char* name;
            if (!route.tryGetParamStringByKey(&name, "UnitConfigName"))
                continue;

            Rail* rail = mP18->parseRail(mPa, idx, name, route, heap);
            if (!rail)
                continue;

            if (sead::SafeString(name) == "Route") {
                if (auto* parsed_route = mMgr->parseRoute(heap, &hash, rail))
                    mRoutes[mNumRoutes++] = parsed_route;
            }
        }
    }

    mNumStaticObjs = mPa->getNumStaticObjs() - 1;
    mInitStatus = InitStatus::StaticLoaded;
    const s32 num_objs = mPa->getNumStaticObjs() - mParsedNumStaticObjs;
    if (num_objs >= 1) {
        for (s32 i = 0; i < num_objs; ++i) {
            Object* obj = mPa->getStaticObj_0(mParsedNumStaticObjs + i);
            mPa->parseLinks(obj, 0, mParsedNumStaticObjs, num_objs, heap);
        }

        for (s32 i = 0; i < num_objs; ++i) {
            Object* obj = mPa->getStaticObj_0(mParsedNumStaticObjs + i);
            if (obj->getLinkData())
                obj->getLinkData()->setupLinks(mPa, obj, heap, false);
        }

        for (s32 i = 0; i < num_objs; ++i) {
            Object* obj = mPa->getStaticObj_0(mParsedNumStaticObjs + i);
            ObjectLinkData* link_data = obj->getLinkData();
            if (!link_data)
                continue;

            if (!obj->checkActorDataFlag(mPa, ActorData::Flag::MapConstPassive) &&
                (link_data->mLinksToSelf.findLinkWithType(MapLinkDefType::Freeze) ||
                 link_data->findLinkWithType(MapLinkDefType::SyncLink))) {
                auto& flags8 = obj->getActorFlags8();
                if (flags8.isOn(ActorFlag8::MapPassive) || flags8.isOn(ActorFlag8::Flag1)) {
                    flags8.reset(ActorFlag8::MapPassive);
                    flags8.reset(ActorFlag8::Flag1);
                    flags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
                    obj->getFlags().set(Object::Flag::HasFreezeOrSyncLink);
                }
            }

            if (!link_data->mGenGroup)
                mPa->buildGenGroup(obj, heap);

            if (obj->getActorFlags8().isOn(ActorFlag8::MapPassive) &&
                (link_data->mCreateLinksSrcObj || link_data->mDeleteLinksSrcObj)) {
                obj->getActorFlags8().set(ActorFlag8::HasCreateOrDeleteLink);
            }
        }
    }
}

int PlacementMap::getStaticCompoundIdFromPosition(const Object& object) const {
    if (mMgr->isShrineOrDivineBeast()) {
        return 0;
    }
    return getStaticCompoundIdFromPosition(object.getTranslate().x, object.getTranslate().z);
}
int PlacementMap::getStaticCompoundIdFromPosition(float x, float z) const {
    if (mMgr->isShrineOrDivineBeast()) {
        return 0;
    }
    return getStaticCompoundIdFromPosition(sead::Vector3f(x, 0, z));
}
int PlacementMap::getStaticCompoundIdFromPosition(const sead::Vector3f& pos) const {
    if (mMgr->isShrineOrDivineBeast()) {
        return 0;
    }
    float dx = (pos.x - (1000 * mCol - 5000));
    float dz = (pos.z - (1000 * mRow - 4000));
    return (2 * (dz > 500.0f)) + (dx > 500.0f);
}

bool PlacementMap::isDynamicLoaded(const sead::Vector3f& pos) {
    int idx = getStaticCompoundIdFromPosition(pos);
    return mRes[idx].mStatus == HkscRes::Status::InWorld;
}

void PlacementMap::clearDynamicGroupStaticCompoundRequests() {
    if (mDynamicGroupIdx < 0)
        return;

    const int num_objs = mPa->getNumObjs(mDynamicGroupIdx);
    for (int i = 0; i < num_objs; i++) {
        Object* obj = mPa->getObj(mDynamicGroupIdx, i);
        obj->resetFlags0(Object::Flag0::StaticCompoundInstanceEnableRequested);
    }
}

bool PlacementMap::checkDynamicGroupActorsSpawned() {
    if (mDynamicGroupIdx < 0) {
        return true;
    }
    bool ret = true;
    int num_objs = mPa->getNumObjs(mDynamicGroupIdx);

    for (int i = 0; i < num_objs; i++) {
        Object* obj = mPa->getObj(mDynamicGroupIdx, i);
        obj->setFlags0(Object::Flag0::DynamicGroupActor);

        const auto& flags = obj->getFlags0();
        if (flags.isOn(Object::Flag0::MapPassiveSpawnRequested) ||
            flags.isOn(Object::Flag0::ActorSpawnRequested)) {
            ret &= flags.isOn(Object::Flag0::ActorSpawned);
        }
        if (flags.isOn(Object::Flag0::GenGroupSpawnInProgress) ||
            flags.isOn(Object::Flag0::ActorSpawnPending)) {
            ret = false;
        }
    }

    return ret;
}

bool PlacementMap::loadDynamicMap() {
    if (mDynamicGroupIdx >= 0) {
        return true;
    }

    sead::ReadWriteLock* lock = &mPa->mLock;
    lock->writeLock();
    mDynamicGroupIdx = mPa->allocGroupForDynamicMap(this);
    lock->writeUnlock();

    if (mDynamicGroupIdx < 0) {
        return false;
    }

    res::LoadRequest arg;
    arg.mRequester = "PlacementMap";
    arg.mIsOnDemandLoad = 1;

    sead::FixedSafeString<128> path;

    int path_len = mMubinPath.findIndex(".");
    path.copy(mMubinPath, path_len);
    if (act::ActorDebug::instance() &&
        (act::ActorDebug::instance()->hasFlag(act::ActorDebug::Flag::LoadPastAssets))) {
        path.append("_DynamicPast.mubin");
    } else if (Patrol::instance() && Patrol::instance()->mLoadStaticPhysUnstableMapUnit) {
        path.append("_Dynamic_PhysUnstable.mubin");
    } else if (PlacementMgr::instance()->isGrudgeMerge() || mMgr->isShrineOrDivineBeast()) {
        path.append("_Dynamic.mubin");
    } else {
        path.append("_Dynamic_NoGrudgeMerge.mubin");
    }
    if (aoc::Manager::instance()) {
        arg.mAocFileDevice = aoc::Manager::instance()->getFileDeviceForMapFile(path);
    }
    return mDynamicMubinRes.requestLoad(path, &arg, 0);
}

// Objects: Static and Dynamic
PlacementMap::MapObjStatus PlacementMap::parseStaticCompound(int hksc_idx) {
    res::Handle* handle = &mRes[hksc_idx].mRes;
    if (!handle->isReadyOrNeedsParse()) {
        return MapObjStatus::NotReady;
    }
    handle->parseResource(nullptr);
    if (handle->checkLoadStatus()) {
        return MapObjStatus::Ready;
    }

    auto* resource = handle->getResource();
    auto* sc = sead::DynamicCast<phys::StaticCompound>(resource);

    sc->applyExtraTransforms(mMat);
    for (int i = mParsedNumStaticObjs; i <= mNumStaticObjs; i++) {
        updateObjectCollisionAndId(hksc_idx, mPa->getStaticObj_0(i));
    }
    const int gid = mDynamicGroupIdx;
    if (gid >= 0) {
        int n = mPa->getNumObjs(gid);
        for (int i = 0; i < n; i++) {
            updateObjectCollisionAndId(hksc_idx, mPa->getObj(gid, i));
        }
    }
    return MapObjStatus::Loading;
}

void PlacementMap::setStaticCompoundInstanceEnabled(Object* obj, bool enabled) {
    if (obj->getStaticCompoundActorId() < 0) {
        return;
    }
    const auto lock = sead::makeScopedLock(mCs);

    if (enabled == obj->getFlags0().isOn(Object::Flag0::StaticCompoundInstanceEnabled)) {
        return;
    }
    if (enabled) {
        obj->setFlags0(Object::Flag0::StaticCompoundInstanceEnabled);
    } else {
        obj->resetFlags0(Object::Flag0::StaticCompoundInstanceEnabled);
    }

    int idx = getStaticCompoundIdFromPosition(obj->getTranslate());
    auto* resource = mRes[idx].mRes.getResource();
    if (auto* sc = sead::DynamicCast<ksys::phys::StaticCompound>(resource)) {
        s16 sc_id = obj->getStaticCompoundActorId();
        sc->setInstanceEnabled(sc_id, enabled);
    }
}

// TODO: rename this to what removeUnusedStaticActors() and/or updateDynamicMaps() does
int PlacementMap::doSomethingStaticCompound(int hksc_idx) {
    auto* resource = mRes[hksc_idx].mRes.getResource();
    if (auto* sc = sead::DynamicCast<phys::StaticCompound>(resource)) {
        if (!sc->isAnyRigidBodyAddedToWorld() && !sc->isAnyRigidBodyAddedOrBeingAddedToWorld()) {
            sc->addToWorld();
        }
    }
    return 1;
}
bool PlacementMap::loadStaticCompound(int hksc_idx, bool auto_gen_mu, bool req_arg_8) {
    sead::FixedSafeString<0x100> path;
    res::LoadRequest arg;

    arg.mRequester = "PlacementMgr";
    arg.mHasHandle = req_arg_8;
    arg.mIsOnDemandLoad = 1;

    const auto lock = sead::makeScopedLock(mCs);

    if (auto_gen_mu) {
        path.format("Physics/StaticCompoundForAutoGenMU/%s-%d.hksc", mFolderAndFile.cstr(),
                    hksc_idx);
    } else {
        if (mMgr->isShrineOrDivineBeast()) {
            path.format("Physics/StaticCompound/%d.hksc", mFolderAndFile.cstr());
        } else {
            path.format("Physics/StaticCompound/%s-%d.hksc", mFolderAndFile.cstr(), hksc_idx);
        }
    }
    if (aoc::Manager::instance()) {
        arg.mAocFileDevice = aoc::Manager::instance()->getFileDeviceForStaticCompound(path);
    }

    return mRes[hksc_idx].mRes.requestLoad(path, &arg, 0);
}

// Should this be cleanupStaticCompound, unloadStaticCompound
void PlacementMap::cleanupPhysics() {
    const auto lock = sead::makeScopedLock(mCs);

    for (int i = 0; i < 4; i++) {
        auto resource = mRes[i].mRes.getResource();
        if (auto* sc = sead::DynamicCast<phys::StaticCompound>(resource)) {
            sc->removeFromWorldImmediately();
        }
        mRes[i].mRes.requestUnload2();
        mRes[i].mStatus = HkscRes::Status::Unloaded;
    }
    mInitStatus = InitStatus::StaticLoaded;
}

PlacementMap::MapObjStatus PlacementMap::parseDynamicMap() {
    if (!mDynamicMubinRes.isReadyOrNeedsParse()) {
        return MapObjStatus::NotReady;
    }
    mDynamicMubinRes.parseResource(nullptr);
    if (mDynamicMubinRes.checkLoadStatus()) {
        sead::ReadWriteLock* lock = &mPa->mLock;
        lock->writeLock();
        mPa->resetGroup(mDynamicGroupIdx);
        mDynamicGroupIdx = 0xFFFFFFFF;
        lock->writeUnlock();
        return MapObjStatus::Ready;
    }
    auto* r = mDynamicMubinRes.getResource();
    auto* resource = sead::DynamicCast<sead::DirectResource>(r);

    sead::ReadWriteLock* lock = &mPa->mLock;
    lock->writeLock();
    parseMap_(0, resource->getRawData(), mDynamicGroupIdx, mIdx);
    lock->writeUnlock();
    return MapObjStatus::Loading;
}

bool PlacementMap::loadStaticMap_(bool load) {
    if (!mMubinPath.isEmpty()) {
        mStaticMapParsed = true;
        if (!mSkipLoadStaticMap) {
            doLoadStaticMap_(load);
        }
    }
    return true;
}

// NON_MATCHING: the control flow and instructions are identical; the compiler only schedules the
// argument setup of the suffix append memcpys in a different order (it materialises the appended
// string literal's address before the destination pointer).
void PlacementMap::doLoadStaticMap_(bool load) {
    res::LoadRequest arg;
    arg.mRequester = "PlacementMap";
    if (mDistanceToCurrentMapUnit >= 1)
        arg.mLaneId = 0;
    arg.mIsOnDemandLoad = 1;
    arg.mHasHandle = 1;

    sead::FixedSafeString<128> path;
    if (load) {
        path.copy(mMubinPath);
    } else {
        path.copy(mMubinPath, mMubinPath.findIndex("."));

        if (act::ActorDebug::instance() &&
            (act::ActorDebug::instance()->hasFlag(act::ActorDebug::Flag::LoadPastAssets))) {
            path.append("_StaticPast.mubin");
        } else if (Patrol::instance() && Patrol::instance()->mLoadStaticPhysUnstableMapUnit) {
            path.append("_Static_PhysUnstable.mubin");
        } else if (PlacementMgr::instance()->isGrudgeMerge() || mMgr->isShrineOrDivineBeast()) {
            path.append("_Static.mubin");
        } else {
            path.append("_Static_NoGrudgeMerge.mubin");
        }
    }

    if (aoc::Manager::instance()) {
        aoc::Manager::instance()->getFileDeviceForMap(&arg.mAocFileDevice, &arg.mPackHandle, path);
    }

    mStaticMubinRes.requestLoad(path, &arg, 0);
}

void PlacementMap::resetDynamic() {
    sead::ReadWriteLock* rw_lock = &mPa->mLock;
    rw_lock->writeLock();
    mPa->resetGroup(mDynamicGroupIdx);
    mDynamicGroupIdx = 0xFFFFFFFF;
    rw_lock->writeUnlock();

    const auto lock = sead::makeScopedLock(mCs);
    mDynamicMubinRes.requestUnload();
}

void PlacementMap::unloadStaticMubin() {
    if (mInitStatus != InitStatus::None) {
        mStaticMubinRes.requestUnload2();
        mInitStatus = InitStatus::None;
    }
}

void PlacementMap::unload() {
    sead::ReadWriteLock* rw_lock = &mPa->mLock;
    rw_lock->writeLock();
    mPa->resetGroup(mDynamicGroupIdx);
    mDynamicGroupIdx = 0xFFFFFFFF;
    rw_lock->writeUnlock();

    const auto lock = sead::makeScopedLock(mCs);
    mDynamicMubinRes.requestUnload();
}

phys::StaticCompoundRigidBodyGroup* PlacementMap::getFieldBodyGroup(int field_group_idx) {
    const auto lock = sead::makeScopedLock(mCs);

    auto* r = mRes[0].mRes.getResource();
    if (auto* sc = sead::DynamicCast<phys::StaticCompound>(r)) {
        if (field_group_idx < sc->getNumFieldBodyGroups()) {
            return sc->getFieldBodyGroup(field_group_idx);
        }
    }
    return nullptr;
}

void PlacementMap::init(int idx, int map_kind, s8 column, s8 row,
                        const sead::SafeString& mubin_path, const sead::SafeString& folder_and_file,
                        int open_world_map_idx, bool skip_load_static_map) {
    mMapKind = map_kind;
    mIdx = idx;
    mCol = column;
    mRow = row;
    mMubinPath.copy(mubin_path);
    mFolderAndFile.copy(folder_and_file);
    mOpenWorldMapIdx = open_world_map_idx;
    mSkipLoadStaticMap = skip_load_static_map;
}

void PlacementMap::unloadHksc(int hksc_idx) {
    mRes[hksc_idx].mRes.requestUnload();
}

void PlacementMap::HkscRes::cleanup() {
    auto* r = mRes.getResource();
    if (auto sc = sead::DynamicCast<phys::StaticCompound>(r)) {
        if (sc->isAnyRigidBodyAddedToWorld()) {
            sc->removeFromWorldImmediately();
        }
    }
}

}  // namespace ksys::map
