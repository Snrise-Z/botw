#include "KingSystem/Map/mapPlacementActors.h"

#include <basis/seadNew.h>
#include <cstring>
#include <new>
#include <prim/seadScopedLock.h>
#include <time/seadTickTime.h>
#include "Game/AOC/aocHardModeManager.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace ksys::map {

static const sead::SafeString sLinkTagNone("LinkTagNone");

f32 PlacementActors::getMaxTraverseDistForGenGroupRecursively(Object* obj,
                                                              sead::PtrArray<Object>* objects) {
    if (obj == nullptr)
        return 0.0;

    if (objects->search(obj) >= 0)
        return 0.0;

    if (obj->isMapPassive(this))
        return 0.0;

    if (obj->checkActorDataFlag(this, ActorData::Flag::MapConstPassive) &&
        !obj->getActorFlags8().isOn(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall)) {
        ObjectLinkData* link_data = obj->getLinkData();
        if (link_data == nullptr)
            return 0.0;

        if (link_data->mLinksToSelf.links.size() == 0 && link_data->mLinksOther.links.size() == 1 &&
            link_data->mLinksOther.links[0].type == MapLinkDefType::SyncLink)
            return 0.0;
    }

    if (obj->getFlags().isOn(Object::Flag::IsLinkTag))
        return 0.0;

    f32 max_dist = obj->getDispDistance(this, false, false);

    ObjectLinkData* link_data = obj->getLinkData();
    if (link_data == nullptr)
        return max_dist;

    if (objects->size() < objects->capacity())
        objects->pushBack(obj);

    for (auto& link : link_data->mLinksOther.links) {
        if (!ObjectLink::isPlacementLODOrForSaleLink(link.type)) {
            f32 dist = getMaxTraverseDistForGenGroupRecursively(link.other_obj, objects);
            max_dist = max_dist > dist ? max_dist : dist;
        }
    }

    for (auto& link : link_data->mLinksCs.links) {
        f32 dist = getMaxTraverseDistForGenGroupRecursively(link.other_obj, objects);
        max_dist = max_dist > dist ? max_dist : dist;
    }

    for (auto& link : link_data->mLinksToSelf.links) {
        if (!ObjectLink::isPlacementLODOrForSaleLink(link.type)) {
            f32 dist = getMaxTraverseDistForGenGroupRecursively(link.other_obj, objects);
            max_dist = max_dist > dist ? max_dist : dist;
        }
    }

    return max_dist;
}

void PlacementActors::addAllLinkedActorsToGenGroupRecursively(Object* obj,
                                                              sead::PtrArray<Object>* objects,
                                                              sead::PtrArray<Object>* map_passive,
                                                              f32 max_dist) {
    if (obj == nullptr)
        return;

    bool is_link_tag_none = false;
    if (obj->getFlags().isOn(Object::Flag::IsLinkTag))
        is_link_tag_none = sLinkTagNone == obj->getUnitConfigName();

    bool is_map_passive_or_in_gen_group = obj->isMapPassive(this);
    if (!is_map_passive_or_in_gen_group &&
        obj->checkActorDataFlag(this, ActorData::Flag::MapConstPassive) &&
        !obj->getActorFlags8().isOn(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall)) {
        ObjectLinkData* link_data = obj->getLinkData();
        if (link_data == nullptr ||
            (link_data->mLinksToSelf.links.size() == 0 &&
             link_data->mLinksOther.links.size() == 1 &&
             link_data->mLinksOther.links[0].type == MapLinkDefType::SyncLink))
            is_map_passive_or_in_gen_group = true;
    }

    if (is_map_passive_or_in_gen_group) {
        f32 dist = obj->getDispDistance(this, false, false);
        if (!(dist < max_dist))
            return;

        if (!obj->checkActorDataFlag(this, ActorData::Flag::MapConstPassive))
            return;

        if (obj->checkActorDataFlag(this, ActorData::Flag::_47))
            return;

        obj->setTraverseDist(max_dist);
        return;
    }

    if (objects->search(obj) >= 0)
        return;

    if (map_passive->search(obj) >= 0)
        return;

    ObjectLinkData* link_data = obj->getLinkData();
    if (link_data == nullptr) {
        if (obj->isNpcOrActiveOrMapPassiveOrFlag1())
            return;

        sead::FixedSafeString<128> path;
        makeProjectMapMuuntPath(path, obj);
        return;
    }

    if (is_link_tag_none) {
        if (map_passive->size() < map_passive->capacity())
            map_passive->pushBack(obj);
    } else {
        if (objects->size() < objects->capacity())
            objects->pushBack(obj);
    }

    for (auto& link : link_data->mLinksOther.links) {
        if (!ObjectLink::isPlacementLODOrForSaleLink(link.type))
            addAllLinkedActorsToGenGroupRecursively(link.other_obj, objects, map_passive, max_dist);
    }

    for (auto& link : link_data->mLinksCs.links) {
        addAllLinkedActorsToGenGroupRecursively(link.other_obj, objects, map_passive, max_dist);
    }

    for (auto& link : link_data->mLinksToSelf.links) {
        if (!ObjectLink::isPlacementLODOrForSaleLink(link.type))
            addAllLinkedActorsToGenGroupRecursively(link.other_obj, objects, map_passive, max_dist);
    }
}

// NON_MATCHING: the compiler emits the GenGroup zero-initialisation as wider merged stores and
// schedules the stack PtrArray setup and register allocation differently. Logic is identical.
bool PlacementActors::buildGenGroup(Object* obj, sead::Heap* heap) {
    if (obj->getFlags().isOn(Object::Flag::IsLinkTag)) {
        if (sLinkTagNone == obj->getUnitConfigName())
            return true;
    }

    Object* objects_buf[0x200];
    sead::PtrArray<Object> objects;
    objects.setBuffer(0x200, objects_buf);
    objects.clear();

    f32 max_dist = getMaxTraverseDistForGenGroupRecursively(obj, &objects);

    objects.clear();

    Object* map_passive_buf[0x20];
    sead::PtrArray<Object> map_passive;
    map_passive.setBuffer(0x20, map_passive_buf);
    map_passive.clear();

    addAllLinkedActorsToGenGroupRecursively(obj, &objects, &map_passive, max_dist);

    const s32 num_objects = objects.size();
    if (num_objects < 2)
        return true;

    auto* gen = new (heap, 8) GenGroup;
    if (gen == nullptr)
        return false;

    gen->mNumObjects = num_objects;
    if (!gen->mObjects.tryAllocBuffer(num_objects, heap, 8)) {
        gen->mObjects.freeBuffer();
        delete gen;
        return false;
    }

    s32 create_count = 0;
    Object* create_src = nullptr;
    s32 delete_count = 0;
    Object* delete_src = nullptr;

    for (Object& o : objects) {
        if (o.getFlags().isOn(Object::Flag::IsLinkTag))
            continue;

        ObjectLinkData* link_data = o.getLinkData();
        link_data->setGenGroup(gen);

        if (gen->mObjects.search(&o) == -1)
            gen->mObjects.pushBack(&o);

        if (o.getFlags().isOn(Object::Flag::IsLinkTag))
            ++gen->mNumLinkTags;

        if (gen->mFlags1c.mHasEnemyOrNpc == 0 && o.isEnemyOrNpc(this))
            gen->mFlags1c.mHasEnemyOrNpc = 1;

        if (create_count >= 0) {
            Object* src = link_data->mCreateLinksSrcObj;
            if (create_src == nullptr) {
                create_src = src;
                if (src != nullptr)
                    ++create_count;
            } else if (src == create_src) {
                ++create_count;
            } else {
                create_count = -1;
            }
        }

        if (delete_count >= 0) {
            Object* src = link_data->mDeleteLinksSrcObj;
            if (delete_src == nullptr) {
                delete_src = src;
                if (src != nullptr)
                    ++delete_count;
            } else if (src == delete_src) {
                ++delete_count;
            } else {
                delete_count = -1;
            }
        }
    }

    for (Object& o : objects) {
        if (!o.getFlags().isOn(Object::Flag::IsLinkTag))
            continue;

        ObjectLinkData* link_data = o.getLinkData();
        link_data->setGenGroup(gen);

        if (gen->mObjects.search(&o) == -1)
            gen->mObjects.pushBack(&o);

        if (o.getFlags().isOn(Object::Flag::IsLinkTag))
            ++gen->mNumLinkTags;
    }

    if (map_passive.size() == 1) {
        Object* o = map_passive[0];
        ObjectLinkData* link_data = o->getLinkData();
        if (link_data != nullptr) {
            const s32 remaining = num_objects - gen->mNumLinkTags;
            if (link_data->mLinksToSelf.links.size() >= remaining) {
                bool value = false;
                if (create_count == 0 || create_count == remaining) {
                    if (delete_count == 0 || delete_count == remaining)
                        value = create_count > 0 || delete_count > 0;
                }
                gen->mFlags1c.mX1e = value;
            }
        }
    }

    return true;
}

void PlacementActors::removeInnerData1() {
    mInnerDataIdx = 0;
}

// NON_MATCHING: the move that materialises the return value and the move that resets the
// index are emitted in the opposite order.
bool PlacementActors::removeInnerData2() {
    sead::TickTime start;
    bool result;

    if (mInnerDataIdx < 0) {
        if (mPreActorPool != nullptr)
            mPreActorPool->freeObjects();
        memset(mX_f8, 0, sizeof(mX_f8));
        result = true;
    } else {
        deleteActorData(&mActorData[mInnerDataIdx]);
        ++mInnerDataIdx;

        while (mInnerDataIdx != 6000) {
            if (start.diffToNow().toMilliSeconds() > 9)
                return false;

            deleteActorData(&mActorData[mInnerDataIdx]);
            ++mInnerDataIdx;
        }

        mInnerDataIdx = -1;
        result = false;
    }

    return result;
}

// NON_MATCHING: the trailing memset is emitted as a sibling call instead of a call followed by
// the function's epilogue.
void PlacementActors::clearActorDataAndObjects() {
    for (s32 i = 0; i < mActorData.size(); ++i)
        deleteActorData(&mActorData[i]);

    if (mPreActorPool != nullptr)
        mPreActorPool->freeObjects();

    memset(mX_f8, 0, sizeof(mX_f8));
}

void PlacementActors::checkResLoadStartedAndFailed() {
    for (s32 i = 0; i < mActorData.size(); ++i) {
        if (mActorData[i].mResDerived.requestedLoad())
            return;
    }
}

PlacementActors::~PlacementActors() {
    for (s32 i = 0; i < mActorData.size(); ++i)
        deleteActorData(&mActorData[i]);

    delete mPreActorPool;
    mPreActorPool = nullptr;

    delete mAreaMgr;
    mAreaMgr = nullptr;
}

// Traverse distances (in metres) indexed by the integer part of the bounding radius of an actor.
static const f32 sPassiveTraverseDistTable[] = {
    80.0,  100.0, 130.0, 154.0,  169.0,  184.0,  215.0,  246.0,  277.0,  308.0,
    354.0, 400.0, 446.0, 492.0,  539.0,  600.0,  650.0,  700.0,  750.0,  800.0,
    850.0, 900.0, 950.0, 1000.0, 1050.0, 1100.0, 1300.0, 1400.0, 1500.0, 1600.0,
};

static const f32 sNonPassiveTraverseDistTable[] = {
    70.0,  80.0,  90.0,  100.0, 110.0, 120.0, 140.0, 160.0,
    180.0, 200.0, 230.0, 260.0, 290.0, 320.0, 350.0,
};

f32 getActorTraverseDist(const sead::SafeString& name, f32 value) {
    const f32 traverse_dist = act::InfoData::instance()->getTraverseDist(name.cstr());
    if (traverse_dist > 0.0f) {
        const char* profile;
        act::InfoData::instance()->getActorProfile(&profile, name.cstr());
        const sead::SafeString profile_str(profile);
        if (profile_str.findIndex("Enemy") != -1 || profile_str.findIndex("NPC") != -1)
            return traverse_dist * 0.7f;
        return traverse_dist;
    }

    f32 bounding = act::InfoData::instance()->getBoundingForTraverse(name.cstr());
    if (bounding <= 0.0f)
        bounding = value;

    const char* profile;
    act::InfoData::instance()->getActorProfile(&profile, name.cstr());
    const sead::SafeString profile_str(profile);
    if (profile_str.findIndex("Passive") != -1) {
        if (bounding < 0.3f)
            return 30.0f;
        if (bounding < 0.5f)
            return 50.0f;

        s32 idx = static_cast<s32>(bounding);
        if (idx > 29)
            idx = 29;
        return sPassiveTraverseDistTable[idx];
    }

    if (bounding < 0.3f)
        return 40.0f;
    if (bounding < 0.5f)
        return 45.0f;
    if (bounding < 0.8f)
        return 50.0f;

    s32 idx = static_cast<s32>(bounding);
    if (idx > 14)
        idx = 14;
    return sNonPassiveTraverseDistTable[idx] * 0.8f;
}

f32 getActorTraverseDistPlus100(const sead::SafeString& name, f32 value) {
    return getActorTraverseDist(name, value) + 100.0f;
}

// NON_MATCHING: register allocation and instruction scheduling differ (several locals are spilled
// instead of kept in registers and the two counting loops and the fallback search are laid out
// differently); the control flow and all calls are identical.
void PlacementActors::parseLinks(Object* obj, s32 group, s32 first_idx, s32 num_objs,
                                 sead::Heap* heap) {
    MubinIter links_to_obj;
    MubinIter links_to_rail;
    const bool has_links_to_obj =
        obj->getMubinIter().tryGetParamIterByKey(&links_to_obj, "LinksToObj");
    const bool has_links_to_rail =
        obj->getMubinIter().tryGetParamIterByKey(&links_to_rail, "LinksToRail");
    if (!has_links_to_obj && !has_links_to_rail)
        return;

    const s32 num_obj_links = links_to_obj.getSize();
    const s32 num_rail_links = links_to_rail.getSize();
    if (num_obj_links == 0 && num_rail_links == 0)
        return;

    const bool flags8_cleared = obj->isFlags8Cleared();
    const bool is_map_passive = flags8_cleared ? false : obj->isMapPassive(this);

    s32 num_link_tags = 0;
    s32 num_demo_member = 0;
    s32 num_other = 0;
    s32 num_cs = 0;

    if (num_obj_links >= 1) {
        if (!flags8_cleared && !is_map_passive) {
            for (s32 i = 0; i < num_obj_links; ++i) {
                MubinIter iter;
                if (!links_to_obj.tryGetIterByIndex(&iter, i))
                    continue;

                u32 dest_hash;
                if (!iter.tryGetParamUIntByKey(&dest_hash, "DestUnitHashId"))
                    continue;

                const char* def_name;
                if (!iter.tryGetParamStringByKey(&def_name, "DefinitionName"))
                    continue;

                const MapLinkDefType type = ObjectLink::getTypeForName(def_name);
                if (type == MapLinkDefType::DemoMember)
                    ++num_demo_member;
                else if (static_cast<s32>(type) < 0x20)
                    ++num_other;
                else if (static_cast<u32>(type) - 0x20u < 9u)
                    ++num_cs;

                ++num_link_tags;
            }
        } else {
            s32 invalid_type = -1;
            for (s32 i = 0; i < num_obj_links; ++i) {
                MubinIter iter;
                if (!links_to_obj.tryGetIterByIndex(&iter, i))
                    continue;

                u32 dest_hash;
                if (!iter.tryGetParamUIntByKey(&dest_hash, "DestUnitHashId"))
                    continue;

                const char* def_name;
                if (!iter.tryGetParamStringByKey(&def_name, "DefinitionName"))
                    continue;

                const MapLinkDefType type = ObjectLink::getTypeForName(def_name);
                if (type == MapLinkDefType::SyncLink)
                    continue;

                if (is_map_passive && type != MapLinkDefType::PlacementLOD) {
                    invalid_type = static_cast<s32>(type);
                    continue;
                }

                if (type == MapLinkDefType::DemoMember)
                    ++num_demo_member;
                else if (static_cast<s32>(type) < 0x20)
                    ++num_other;
                else if (static_cast<u32>(type) - 0x20u < 9u)
                    ++num_cs;

                ++num_link_tags;
            }

            if (invalid_type >= 0) {
                sead::FormatFixedSafeString<128> msg(
                    "MapConstPassiveはMapUnitリンク[%s]を自ら出すことは出来ません",
                    ObjectLink::getDescriptionForType(static_cast<MapLinkDefType>(invalid_type)));
                printDebugMsg(obj, msg, nullptr);
            }
        }
    }

    if (num_rail_links < 1 && num_link_tags < 1)
        return;

    bool ok = obj->allocLinkData(heap);
    if (ok && num_link_tags >= 1)
        ok = obj->getLinkData()->allocLinks(num_demo_member, num_other, num_cs, heap);
    if (ok && num_rail_links >= 1)
        ok = obj->getLinkData()->allocRails(num_rail_links, heap);
    if (!ok) {
        sead::FixedSafeString<128> path;
        makeProjectMapMuuntPath(path, obj);
        return;
    }

    if (num_obj_links >= 1) {
        const s32 last_idx = first_idx + num_objs - 1;
        const s32 group_idx = static_cast<u32>(group) < 10 ? group : 0;

        if (group == 0) {
            for (s32 i = 0; i < num_obj_links; ++i) {
                MubinIter iter;
                if (!links_to_obj.tryGetIterByIndex(&iter, i))
                    continue;

                u32 dest_hash;
                if (!iter.tryGetParamUIntByKey(&dest_hash, "DestUnitHashId"))
                    continue;

                Object* other = mPreActorPool->findObjByHash(&dest_hash, 0, first_idx, last_idx);
                if (other == nullptr) {
                    other = mPreActorPool->findObjByHashInAllGroups(&dest_hash, first_idx, last_idx,
                                                                    nullptr);
                    if (other == nullptr && num_objs >= 1) {
                        auto& grp = mPreActorPool->getGroup(group_idx);
                        for (s32 j = 1; j < num_objs; ++j) {
                            const s32 idx = first_idx + j - 1;
                            Object* candidate =
                                static_cast<u32>(idx) < static_cast<u32>(grp.mCapacity) ?
                                    &grp.mObjects[idx] :
                                    grp.mObjects;
                            if (candidate->getHashId() == dest_hash) {
                                other = candidate;
                                break;
                            }
                        }
                    }
                    if (other == nullptr)
                        continue;
                }

                ObjectLinkData* link_data = obj->getLinkData();
                if (link_data == nullptr)
                    continue;

                const char* def_name;
                if (!iter.tryGetParamStringByKey(&def_name, "DefinitionName"))
                    continue;

                if (link_data->addLink(other, def_name, is_map_passive, obj, &iter))
                    other->incrementLinkNum();
            }
        } else {
            for (s32 i = 0; i < num_obj_links; ++i) {
                MubinIter iter;
                if (!links_to_obj.tryGetIterByIndex(&iter, i))
                    continue;

                u32 dest_hash;
                if (!iter.tryGetParamUIntByKey(&dest_hash, "DestUnitHashId"))
                    continue;

                Object* other =
                    mPreActorPool->findObjByHash(&dest_hash, group_idx, first_idx, last_idx);
                if (other == nullptr)
                    other = mPreActorPool->findObjByHashInAllGroups(&dest_hash, first_idx, last_idx,
                                                                    nullptr);
                if (other == nullptr)
                    continue;

                ObjectLinkData* link_data = obj->getLinkData();
                if (link_data == nullptr)
                    continue;

                const char* def_name;
                if (!iter.tryGetParamStringByKey(&def_name, "DefinitionName"))
                    continue;

                if (link_data->addLink(other, def_name, is_map_passive, obj, &iter))
                    other->incrementLinkNum();
            }
        }
    }

    if (obj->getRails() != nullptr && num_rail_links >= 1) {
        s32 out_idx = 0;
        for (s32 i = 0; i < num_rail_links; ++i) {
            MubinIter iter;
            if (!links_to_rail.tryGetIterByIndex(&iter, i))
                continue;

            u32 dest_hash;
            if (!iter.tryGetParamUIntByKey(&dest_hash, "DestUnitHashId"))
                continue;

            auto** rails = static_cast<Rail**>(obj->getRails());
            rails[out_idx] = mP18->findRail(dest_hash);
            ++out_idx;
        }
    }

    return;
}

Object* PlacementActors::getObj(int group_idx, int object_idx) {
    auto& group = mPreActorPool->getGroup(group_idx);
    if (static_cast<u32>(object_idx) < static_cast<u32>(group.mCapacity))
        return &group.mObjects[object_idx];
    return group.mObjects;
}

void PlacementActors::freeObjects() {
    if (mPreActorPool != nullptr)
        mPreActorPool->freeObjects();
}

void PlacementActors::x_9() {
    const auto lock = sead::makeScopedLock(mMutex);

    for (s32 i = 0; i < s32(std::size(mX_f8)); ++i) {
        Object* obj = mX_f8[i];
        if (obj == nullptr)
            continue;

        if (!obj->shouldSkipSpawn()) {
            if (obj->getFlags0().isOn(Object::Flag0::_1))
                PlacementMgr::instance()->disableObjStaticCompound_0(obj);
            PlacementMgr::instance()->auto4(obj, true);
        }

        mX_f8[i] = nullptr;
    }
}

void PlacementActors::placeObject(Object* obj) {
    if (obj->getProc() != nullptr || obj->getFlags0().isOn(Object::Flag0::_4))
        obj->spawnGenGroupActorsIfNeeded(nullptr);

    if (obj->shouldSkipSpawn()) {
        PlacementMgr::instance()->disableObjStaticCompound(obj);
        PlacementMgr::instance()->auto4(obj, false);
    }

    if (obj->getActorFlags8().isOn(ActorFlag8::CanGetPouch) && obj->getForSaleLink())
        obj->getActorFlags8().reset(ActorFlag8::CanGetPouch);

    if (obj->getLinkData() != nullptr &&
        (obj->getLinkData()->findLinkWithType(MapLinkDefType::BasicSig) != nullptr ||
         obj->getLinkData()->findLinkWithType(MapLinkDefType::BasicSigOnOnly) != nullptr))
        obj->setFieldATrue();

    // Hash of the "TurnActorBowCharge" tag.
    if (act::InfoData::instance()->hasTag(obj->getUnitConfigName(), (0xD53Au << 16) | 0x8775u)) {
        ObjectLinkData* link_data = obj->getLinkData();
        if (link_data != nullptr &&
            link_data->mLinksToSelf.findLinkWithType(MapLinkDefType::BasicSig) != nullptr)
            obj->getFlags().set(Object::Flag::IsTurnActorBowChargeAndHasBasicSigLink);
    }
}

// NON_MATCHING: register allocation, instruction scheduling and the assignment of stack slots to
// the local InstParamPack/position differ; the control flow and calls are identical.
bool PlacementActors::spawnActor(Object* obj) {
    eco::LevelSensor* level_sensor = eco::Ecosystem::instance()->getLevelSensor();
    act::InstParamPack pack;

    ActorData& data = mActorData[obj->getActorDataIdx()];
    obj->getFlags0().set(Object::Flag0::_80000000);
    if (obj->getActorFlags8().isOn(ActorFlag8::MapPassive))
        obj->getFlags0().set(Object::Flag0::_2);
    else
        obj->getFlags0().set(Object::Flag0::_4);

    const sead::Vector3f position = obj->getTranslate();
    const char* scaled_name = nullptr;
    bool created;

    if (level_sensor->scaleActor(data.mActorName, obj, &scaled_name, &pack, position)) {
        auto* hm = uking::aoc::HardModeManager::instance();
        if (hm != nullptr && hm->checkFlag(uking::aoc::HardModeManager::Flag::EnableHardMode) &&
            hm->isHardModeChangeOn(
                uking::aoc::HardModeManager::HardModeChange::IsLastPlayHardMode)) {
            const char* new_name;
            if (hm->rankUpEnemy(scaled_name, *obj, &new_name))
                created = mActorCreator->requestCreateMapActor(
                    new_name, mHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
            else
                created = mActorCreator->requestCreateMapActor(
                    scaled_name, mHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
        } else {
            created = mActorCreator->requestCreateMapActor(scaled_name, mHeap, &obj->getMubinIter(),
                                                           obj, nullptr, 1, &pack);
        }
    } else {
        auto* hm = uking::aoc::HardModeManager::instance();
        if (hm != nullptr && hm->checkFlag(uking::aoc::HardModeManager::Flag::EnableHardMode) &&
            hm->isHardModeChangeOn(
                uking::aoc::HardModeManager::HardModeChange::IsLastPlayHardMode)) {
            const char* new_name;
            if (hm->rankUpEnemy(data.mActorName, *obj, &new_name))
                created = mActorCreator->requestCreateMapActor(
                    new_name, mHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
            else
                created = mActorCreator->requestCreateMapActor(
                    data.mActorName.cstr(), mHeap, &obj->getMubinIter(), obj, nullptr, 1, nullptr);
        } else {
            created = mActorCreator->requestCreateMapActor(
                data.mActorName.cstr(), mHeap, &obj->getMubinIter(), obj, nullptr, 1, nullptr);
        }
    }

    if (created) {
        obj->getFlags0().reset(Object::Flag0::_80);
        return true;
    }

    if (obj->getActorFlags8().isOn(ActorFlag8::MapPassive))
        obj->getFlags0().reset(Object::Flag0::_2);
    else
        obj->getFlags0().reset(Object::Flag0::_4);
    obj->getFlags0().reset(Object::Flag0::_80000000);
    return false;
}

bool PlacementActors::doSpawn(Object* obj, bool x, bool y) {
    ActorData& data = mActorData[obj->getActorDataIdx()];

    const char* profile;
    if (!act::InfoData::instance()->getActorProfile(&profile, data.mActorName.cstr()))
        return false;

    if (!data.mFlags.isOnBit(ActorData::Flag::_16) && !obj->isEnemyOrNpcOrActiveOrMapPassive())
        return false;

    obj->getFlags0().change(Object::Flag0::_2000, x);

    if (!y)
        return spawnActor(obj);

    if (obj->getLinkData() != nullptr && obj->getLinkData()->mGenGroup != nullptr)
        obj->spawnGenGroupActorsIfNeeded(obj);
    else
        spawnActor(obj);

    const auto& flags = obj->getFlags0();
    if (flags.isAnyOn({Object::Flag0::_2, Object::Flag0::_4}))
        return !flags.isOn(Object::Flag0::_80);
    return false;
}

bool PlacementActors::spawnGenGroupActor(Object* obj, Object* group_obj) {
    const bool unset_flag = group_obj != obj;
    if (unset_flag && !obj->getFlags0().set(Object::Flag0::_10000))
        return false;

    // The original emits a discarded read of the flag word right after setting it; keep it.
    static_cast<void>(obj->getFlags0().isOn(Object::Flag0::_10000));

    bool result = false;
    if (obj->shouldSpawn()) {
        if (!obj->getActorFlags8().isOn(ActorFlag8::MapPassive)) {
            result = spawnActor(obj);
        } else {
            ActorData& data = mActorData[obj->getActorDataIdx()];
            const char* profile;
            if (act::InfoData::instance()->getActorProfile(&profile, data.mActorName.cstr()) &&
                (data.mFlags.isOnBit(ActorData::Flag::_16) ||
                 obj->isEnemyOrNpcOrActiveOrMapPassive())) {
                obj->getFlags0().reset(Object::Flag0::_2000);
                result = spawnActor(obj);
            }
        }
    }

    if (unset_flag)
        obj->getFlags0().reset(Object::Flag0::_10000);

    return result;
}

void PlacementActors::threadSpawnGenGroupActors(const sead::Vector3f& pos,
                                                sead::PtrArray<Object>* objects) {
    PlacementMgr* mgr = PlacementMgr::instance();

    for (s32 i = 0; i < objects->size(); ++i) {
        if (mgr->mFlags.isOn(PlacementMgr::MgrFlag::_2) ||
            mgr->mFlags.isOn(PlacementMgr::MgrFlag::_10000))
            return;

        Object* obj = (*objects)[i];
        if (!obj->getFlags0().set(Object::Flag0::_10000))
            continue;

        if (obj->shouldSpawn()) {
            if (obj->x_13(pos, nullptr, nullptr)) {
                if (!obj->getFlags().isOn(Object::Flag::IsLinkTag)) {
                    if (obj->getLinkData() != nullptr && obj->getLinkData()->mGenGroup != nullptr)
                        obj->spawnGenGroupActorsIfNeeded(obj);
                    else
                        spawnActor(obj);
                }
            }
        } else {
            if (obj->getProc() != nullptr && obj->getLinkData() != nullptr &&
                !obj->getLinkData()->isGroupInitComplete())
                obj->spawnGenGroupActorsIfNeeded(obj);
        }

        obj->getFlags0().reset(Object::Flag0::_10000);
    }
}

}  // namespace ksys::map
