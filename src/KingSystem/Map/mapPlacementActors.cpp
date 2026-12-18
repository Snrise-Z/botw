#include "KingSystem/Map/mapPlacementActors.h"

#include <basis/seadNew.h>
#include <codec/seadHashCRC32.h>
#include <cstring>
#include <gsys/gsysParticleMgr.h>
#include <new>
#include <nn/os.h>
#include <prim/seadScopedLock.h>
#include <time/seadTickTime.h>
#include "Game/AOC/aocHardModeManager.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Effect/eftEffectModelData.h"
#include "KingSystem/Effect/eftEffectModelMgr.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Effect/eftVfxSystemLayout.h"
#include "KingSystem/Graphics/gfxForestRenderer.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Map/mapPlacementTree.h"
#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/System/StagePreActorCache.h"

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

        if (obj->checkActorDataFlag(this, ActorData::Flag::SkipTraverse))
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
                gen->mFlags1c.mHasCreateOrDeleteLinks = value;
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
        memset(mDeletedActorObjs, 0, sizeof(mDeletedActorObjs));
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

    memset(mDeletedActorObjs, 0, sizeof(mDeletedActorObjs));
}

void PlacementActors::checkResLoadStartedAndFailed() {
    for (s32 i = 0; i < mActorData.size(); ++i) {
        if (mActorData[i].mResDerived.requestedLoad())
            return;
    }
}

// NON_MATCHING: codegen only: the compiler writes each ActorData's flag bytes and state as one
// merged word store instead of the original's separate halfword/byte stores and schedules the
// zero-initialisation of the object in a different order; all fields are initialised and every
// call is identical.
PlacementActors::PlacementActors(sead::Heap* heap, act::ActorCreator* actor_creator, s32 num_objs,
                                 sead::Heap* debug_heap)
    : mHeap(heap), mDebugHeap(nullptr), mActorCreator(actor_creator), mP18(nullptr),
      mPreActorPool(nullptr), mActorModels() {
    static_cast<void>(debug_heap);

    mActorModels.initOffset(-1);
    memset(mDeletedActorObjs, 0, sizeof(mDeletedActorObjs));
    mActorDataMapSize = 0;

    // The pool block is cleared before its constructor runs: the constructor does not initialise
    // all of its memory when num_objs is non-positive.
    void* pool_mem = operator new(sizeof(act::PreActorPool), heap, 8);
    memset(pool_mem, 0, sizeof(act::PreActorPool));
    mPreActorPool = new (pool_mem) act::PreActorPool(heap, num_objs);
    mAreaMgr = new (heap, 8) PlacementAreaMgr();
    mDragons[static_cast<s32>(Dragon::Fire)] = nullptr;
    mDragons[static_cast<s32>(Dragon::Ice)] = nullptr;
    mDragons[static_cast<s32>(Dragon::Electric)] = nullptr;

    mActorModels.initOffset(0);
    mInnerDataIdx = 0;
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

Object* PlacementActors::getStaticObj_0(int object_idx) {
    auto& group = mPreActorPool->getGroup(0);
    if (static_cast<u32>(object_idx) < static_cast<u32>(group.mCapacity))
        return &group.mObjects[object_idx];
    return group.mObjects;
}

Object* PlacementActors::getStaticObj_1(int object_idx) {
    auto& group = mPreActorPool->getGroup(0);
    if (static_cast<u32>(object_idx) < static_cast<u32>(group.mCapacity))
        return &group.mObjects[object_idx];
    return group.mObjects;
}

Object* PlacementActors::getStaticObj(int object_idx) {
    auto& group = mPreActorPool->getGroup(0);
    if (static_cast<u32>(object_idx) < static_cast<u32>(group.mCapacity))
        return &group.mObjects[object_idx];
    return group.mObjects;
}

Object* PlacementActors::getStaticObj_2(s32 idx) const {
    auto& group = mPreActorPool->getGroup(0);
    if (static_cast<u32>(idx) < static_cast<u32>(group.mCapacity))
        return &group.mObjects[idx];
    return group.mObjects;
}

int PlacementActors::getNumObjs(int group_idx) const {
    return mPreActorPool->getGroup(group_idx).mNumInUse;
}

int PlacementActors::getStaticNumInUse() {
    return mPreActorPool->getGroup(0).mNumInUse;
}

u32 PlacementActors::getNumStaticObjs() const {
    return mPreActorPool->getGroup(0).mNumInUse;
}

void PlacementActors::setNumInUseForStaticGroup(int num) {
    mPreActorPool->getGroup(0).mNumInUse = num;
}

PlacementMap* PlacementActors::getMapNextGroup(int group_idx) {
    return mPreActorPool->getGroup(group_idx).mMap;
}

s32 PlacementActors::allocGroupForDynamicMap(PlacementMap* pmap) {
    return mPreActorPool->allocGroupForDynamicMap(pmap);
}

void PlacementActors::resetGroup(int group_idx) {
    mPreActorPool->resetGroup(group_idx);
}

s32 PlacementActors::getNumGroups() const {
    return 10;
}

void PlacementActors::reinitActorDataEntryForTreeBuild() {
    for (s32 i = 0; i < mActorDataMapSize; ++i) {
        ActorData& data = mActorData[i];
        initActorDataEntry(&data, data.mActorName.cstr());
    }
}

// NON_MATCHING: the compiler materialises the zero used to clear the new entry's flags as a
// temporary on the stack and copies it into both flag words, instead of storing zero directly;
// the control flow, the map insertion and every call are identical.
s32 PlacementActors::findOrInsertActorData(const char* name) {
    const u32 hash = sead::HashCRC32::calcStringHash(name);

    if (auto* node = mActorDataMap.find(hash))
        return node->value();

    const s32 idx = mActorDataMapSize++;
    ActorData& data = mActorData[idx];
    data.mResDerived.requestedLoad();
    data.mFlags.makeAllZero();
    data.mState = 0;
    initActorDataEntry(&data, name);
    mActorDataMap.insert(hash, s16(idx));
    return idx;
}

// NON_MATCHING: register allocation, stack slot assignment and instruction scheduling differ (the
// parameters and the actor data pointer are assigned different callee-saved registers, the string
// temporaries use different stack slots and the float operands are ordered differently); the
// control flow, every call and every flag update are identical, and the emitted code is within 4%
// of the original's size.
Object* PlacementActors::allocAndInitObj(int group, PlacementMapMgr* mgr,
                                         const char* unit_config_name, MubinIter* iter, u8 idx,
                                         bool x) {
    const char* profile = nullptr;
    if (act::ActorDebug::instance() != nullptr) {
        if (act::InfoData::instance()->getActorProfile(&profile, unit_config_name) && !x) {
            if (!act::ActorDebug::instance()->isProfileEnabled(profile))
                return nullptr;
        }
    }

    Object* obj = mPreActorPool->allocObj(group);
    if (obj == nullptr)
        return nullptr;

    const s32 actor_data_idx = findOrInsertActorData(unit_config_name);
    ActorData& data = mActorData[actor_data_idx];
    obj->initData(iter, idx, actor_data_idx, &data);

    bool value = false;
    if (iter->tryGetParamBoolByKey(&value, "IsLazyTraverse"))
        obj->getFlags0().set(Object::Flag0::IsLazyTraverse);

    if (iter->tryGetParamBoolByKey(&value, "IsHardModeActor"))
        obj->getHardModeFlags().change(Object::HardModeFlag::IsHardModeActor, value);

    if (iter->tryGetParamBoolByKey(&value, "DisableRankUpForHardMode"))
        obj->getHardModeFlags().change(Object::HardModeFlag::DisableRankup, value);

    if (iter->tryGetParamBoolByKey(&value, "IsIchigekiActor"))
        obj->getHardModeFlags().change(Object::HardModeFlag::IsOneHitChallengeActor, value);

    if (profile != nullptr) {
        const sead::SafeString profile_str(profile);
        // The original evaluates both of these but discards the results.
        if (profile_str.findIndex("Area") == -1)
            obj->getScale();
        profile_str.findIndex("Dynamic");
    }

    s32 field_body_group = -1;
    if (iter->tryGetParamIntByKey(&field_body_group, "FieldBodyGroup") && field_body_group >= 0 &&
        !obj->isFlags8Cleared())
        obj->setFieldATrue();

    if (iter->tryGetParamBoolByKey(&value, "TurnActorNearEnemy") && value) {
        const sead::Vector3f& pos = obj->getTranslate();
        const f32 x_plus_240 = pos.x + 240.0f;
        const f32 z_plus_950 = pos.z + 950.0f;
        if (x_plus_240 * x_plus_240 + z_plus_950 * z_plus_950 >= 108900.0f) {
            const f32 x_plus_995 = pos.x + 995.0f;
            const f32 z_minus_1915 = pos.z - 1915.0f;
            if (x_plus_995 * x_plus_995 + z_minus_1915 * z_minus_1915 >= 372100.0f)
                obj->setFieldATrue();
        }
    }

    const s32 map_type = mgr->getMapProperties()->getType();
    if (idx != 0 && map_type == 2)
        obj->setFieldATrue();

    if (!data.mFlags.isOnBit(ActorData::Flag::MessageDialogViewBoard)) {
        const char* unique_name = nullptr;
        if (iter->tryGetParamStringByKey(&unique_name, "UniqueName") && unique_name != nullptr &&
            unique_name[0] != '\0') {
            obj->setFieldATrue();
            obj->getFlags().set(Object::Flag::HasUniqueName);
        }
    }

    s32 init_motion_status = 0;
    if (iter->tryGetParamIntByKey(&init_motion_status, "InitMotionStatus") &&
        init_motion_status != 0)
        obj->setFieldATrue();

    if (data.mActorFlags8.isOn(ActorFlag8::CanGetPouch)) {
        bool is_create_sharp_weapon = false;
        if (iter->tryGetParamBoolByKey(&is_create_sharp_weapon, "IsCreateSharpWeapon") &&
            is_create_sharp_weapon)
            obj->getFlags().set(Object::Flag::IsCreateSharpWeapon);
    }

    gfx::ForestRenderer* forest_renderer = StagePreActorCache::instance()->getForestRenderer();
    if (forest_renderer != nullptr) {
        const s32 index = forest_renderer->findTreeIndex(obj->getTranslate());
        if (index != -1) {
            obj->getFlags0().set(Object::Flag0::ForestRendererEnabled);
            obj->getFlags0().reset(Object::Flag0::MassRendererEnabled);
            obj->getFlags0().set(Object::Flag0::IsForestRendererObject);
            forest_renderer->updateTreeInstance(index, true, true);
        }
    }

    sead::Vector3f traverse_pos;
    if (iter->tryGetFloatArrayByKey(&traverse_pos.x, "TraversePos"))
        obj->getFlags().set(Object::Flag::HasTraversePos);

    if (iter->tryGetParamBoolByKey(&value, "OnlyOne")) {
        data.mFlags.setBit(ActorData::Flag::OnlyOne);
        data.mSavedTranslate = obj->getTranslate();
        data.mSavedRotate = obj->getRotate();
        data.mSavedScale = obj->getScale();
    }

    if (data.mFlags.isOnBit(ActorData::Flag::Dragon)) {
        if (data.mActorName == "Enemy_Dragon_Fire")
            mDragons[static_cast<s32>(Dragon::Fire)] = obj;
        if (data.mActorName == "Enemy_Dragon_Ice")
            mDragons[static_cast<s32>(Dragon::Ice)] = obj;
        if (data.mActorName == "Enemy_Dragon_Electric")
            mDragons[static_cast<s32>(Dragon::Electric)] = obj;
    }

    obj->getFlags0().set(Object::Flag0::StaticCompoundInstanceEnableRequested);
    obj->initTraverseDist(&data);

    return obj;
}

// NON_MATCHING: the compiler keeps the `this` pointer in a callee-saved register instead of
// spilling it to the stack, and picks a different mix of frame-pointer-relative and
// stack-pointer-relative addressing for the string temporaries and local variables. The control
// flow, every call and every flag update are identical; the emitted code is within 0.3% of the
// original's size.
s32 PlacementActors::initActorDataEntry(ActorData* data, const char* name) {
    data->mActorName = name;

    data->mFlags.setBit(ActorData::Flag::MapPassive);
    data->mActorFlags8 = ActorFlag8(0);
    data->mScale = sead::Vector3f::ones;
    data->mTraverseDistOffset = 0.0f;
    data->mDispDistance = 0.0f;
    data->mFlags.setBit(ActorData::Flag::MapActive);

    act::InfoData* info = act::InfoData::instance();

    const char* profile;
    info->getActorProfile(&profile, name);
    const char* actor_class;
    act::ActorTemplate::instance()->getActorClass(&actor_class, profile);
    const sead::SafeString actor_class_str(actor_class);
    const sead::SafeString profile_str(profile);
    const sead::SafeString name_str(name);

    al::ByamlIter iter;
    info->getActorIter(&iter, name, true);
    if (iter.isValid()) {
        if (info->hasTag(iter, 0xcea44072)) {
            data->mActorFlags8.set(ActorFlag8::TreeOrBush);
            data->mFlags.setBit(ActorData::Flag::TreeOrBush);
        } else if (info->hasTag(iter, 0x9adf6fdd) && !info->hasTag(iter, 0x882953b0) &&
                   !info->hasTag(iter, 0xa40dd51c)) {
            data->mActorFlags8.set(ActorFlag8::TreeOrBush);
        }
    }

    f32 dist = -1.0f;
    f32 value = 1.0f;

    if (actor_class_str == "MapConstPassive") {
        data->mActorFlags8.set(ActorFlag8::MapPassive);
        data->mFlags.resetBit(ActorData::Flag::MapActive);
        data->mFlags.setBit(ActorData::Flag::MapConstPassive);
        if (profile_str == "EffectLocater")
            data->mFlags.setBit(ActorData::Flag::IsDynamicMapActor);
    } else if (actor_class_str == "MapDynamicPassive" || actor_class_str == "Item") {
        data->mActorFlags8.set(ActorFlag8::MapPassive);
        data->mFlags.setBit(ActorData::Flag::IsDynamicMapActor);
        if (actor_class_str == "MapDynamicPassive")
            data->mFlags.setBit(ActorData::Flag::MapConstPassive);

        if (iter.isValid() && info->hasTag(iter, 0xf5b585f7)) {
            data->mDispDistance = 50.0f;
        } else if (data->mFlags.isOnBit(ActorData::Flag::TreeOrBush)) {
            data->mDispDistance = 10.0f;
        } else if (name_str.startsWith("Obj_Tree")) {
            data->mDispDistance = 5.0f;
        } else if (actor_class_str == "MapDynamicPassive") {
            data->mDispDistance = 30.0f;
        } else {
            data->mDispDistance = 10.0f;
        }
    } else if (actor_class_str.findIndex("MapConstActive") != -1) {
        if (!iter.isValid() || !info->hasTag(iter, 0xf74a09d6)) {
            data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        } else {
            data->mActorFlags8.set(ActorFlag8::MapPassive);
            data->mFlags.setBit(ActorData::Flag::IsDynamicMapActor);
            data->mDispDistance = 30.0f;
        }
    } else if (actor_class_str == "Enemy" || actor_class_str == "GiantEnemy" ||
               actor_class_str == "Sandworm" || actor_class_str == "Dragon" ||
               actor_class_str == "NPC" || actor_class_str == "DemoNPC" ||
               actor_class_str == "Horse" || actor_class_str == "WolfLink" ||
               actor_class_str.findIndex("Guardian") != -1 || actor_class_str == "LastBoss" ||
               actor_class_str == "Swarm" || actor_class_str == "GelEnemy" ||
               actor_class_str == "SiteBoss") {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        data->mFlags.setBit(ActorData::Flag::EnemyOrNpc);
        data->mFlags.setBit(ActorData::Flag::EnemyOrNpc_DisableFlashback);
        value = 5.0f;
    } else if (actor_class_str == "HavokTestEnemy" ||
               actor_class_str.findIndex("MapDynamicActive") != -1 ||
               actor_class_str.findIndex("MergedDungeonParts") != -1) {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
    } else if (actor_class_str == "Bullet" || actor_class_str == "Armor" ||
               actor_class_str == "Weapon" || actor_class_str == "System" ||
               actor_class_str == "Remains" || actor_class_str.findIndex("EnvSeEmitPoint") != -1) {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
    } else if (actor_class_str.findIndex("Rope") != -1) {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        dist = 50.0f;
        data->mFlags.setBit(ActorData::Flag::TraverseDist800);
    } else if (actor_class_str == "NoWork" || actor_class_str == "Anchor") {
        data->mActorFlags8 = ActorFlag8(0);
    } else if (actor_class_str == "Area" || actor_class_str == "AirWall") {
        data->mTraverseDistOffset = 20.0f;
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        data->mFlags.setBit(ActorData::Flag::TraverseDist400);
        dist = 1.0f;
    } else if (actor_class_str == "LinkTag" || profile_str == "ComplexTag" ||
               actor_class_str == "AreaManagement" || profile_str == "EventTag") {
        dist = 0.0f;
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        data->mFlags.setBit(ActorData::Flag::TraverseDistReset);
    } else if (actor_class_str == "EventArea" || actor_class_str == "CameraTag") {
        data->mTraverseDistOffset = 10.0f;
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        dist = 1.0f;
    } else if (profile_str == "SoleTag" || profile_str == "NoCalcActor") {
        value = 4.0f;
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        data->mFlags.setBit(ActorData::Flag::TraverseDist200);
    } else if (profile_str == "SpotBgmTag") {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        dist = 200.0f;
        data->mFlags.setBit(ActorData::Flag::TraverseDist2000);
    } else if (actor_class_str == "UserEdgeActor") {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        dist = 100.0f;
        if (name_str == "WildHorseCreateTag")
            dist = 200.0f;
        else if (name_str != "WindboxPlace")
            dist = 300.0f;
        data->mFlags.setBit(ActorData::Flag::TraverseDist200);
    } else if (profile_str == "SoundProxy") {
        data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
    } else {
        data->mActorFlags8.set(ActorFlag8::MapPassive);
    }

    if (data->mActorFlags8.isOn(ActorFlag8::MapPassive))
        data->mFlags.setBit(ActorData::Flag::MapConstActive);
    if (actor_class_str.findIndex("MapConstActive") != -1)
        data->mFlags.setBit(ActorData::Flag::MapConstActive);

    // The original evaluates these npc name checks but discards the result.
    static_cast<void>(name_str.findIndex("npc") != -1 || name_str.findIndex("NPC") != -1 ||
                      name_str.findIndex("Npc") != -1);
    if (name_str == "DragonDropItemTarget")
        data->mActorFlags8 = ActorFlag8::DragonDropItemTarget;

    if (dist < 0.0f)
        dist = getActorTraverseDist(name_str, value);
    data->mTraverseDist = dist;
    data->mFlags.setBit(ActorData::Flag::EnableAreaCulling);

    if (iter.isValid()) {
        if (info->hasTag(iter, 0xe91ea5f6))
            data->mActorFlags8.set(ActorFlag8::UndispCutOrPreActorXLinkOrChemical);
        if (info->hasTag(iter, 0x25f0da52))
            data->mFlags.setBit(ActorData::Flag::OnLowTree);
        if (info->hasTag(iter, 0x572de768) && data->mActorFlags8.isOn(ActorFlag8::MapPassive))
            data->mActorFlags8.set(ActorFlag8::Flag1);
        if (info->hasTag(iter, 0xe91ea5f6) && data->mActorFlags8.isOn(ActorFlag8::MapPassive))
            data->mActorFlags8.set(ActorFlag8::Flag1);
        if (info->hasTag(iter, 0x1f5e3abd) && data->mActorFlags8.isOn(ActorFlag8::MapPassive))
            data->mActorFlags8.set(ActorFlag8::Flag1);
        if (info->hasTag(iter, 0xe0194f30) && data->mActorFlags8.isOn(ActorFlag8::MapPassive))
            data->mActorFlags8.set(ActorFlag8::CanGetPouch);
        if (info->hasTag(iter, 0xc4154689))
            data->mFlags.setBit(ActorData::Flag::NoCreateForStackLink);
        if (info->hasTag(iter, 0x9e8d2a01)) {
            data->mFlags.setBit(ActorData::Flag::RevivalRandom);
            data->mFlags.setBit(ActorData::Flag::RevivalEnable);
        } else if (info->hasTag(iter, 0xb0c9e79a)) {
            data->mFlags.setBit(ActorData::Flag::RevivalBloodyMoon);
            data->mFlags.setBit(ActorData::Flag::RevivalEnable);
        } else if (info->hasTag(iter, 0xdeb2c8bd)) {
            data->mFlags.setBit(ActorData::Flag::RevivalEnable);
        } else if (info->hasTag(iter, 0x9e9e131)) {
            data->mFlags.setBit(ActorData::Flag::RevivalUnderGodTimeOrNoneForUsed);
            data->mFlags.setBit(ActorData::Flag::RevivalEnable);
        } else if (info->hasTag(iter, 0x28a3a540)) {
            data->mFlags.setBit(ActorData::Flag::RevivalForUsed);
        } else if (info->hasTag(iter, 0x25cd2b4d)) {
            data->mFlags.setBit(ActorData::Flag::RevivalRandom);
            data->mFlags.setBit(ActorData::Flag::RevivalForDrop);
        } else if (info->hasTag(iter, 0x21f1c37a)) {
            data->mFlags.setBit(ActorData::Flag::RevivalForDrop);
        }
        if (info->hasTag(iter, 0xe1dde8d1))
            data->mFlags.setBit(ActorData::Flag::Fairy);
        if (info->hasTag(iter, 0xac9f717f) || info->hasTag(iter, 0x1ac8f200))
            data->mFlags.setBit(ActorData::Flag::UnderGodForest);
        if (info->hasTag(iter, 0x3f7bf58e))
            data->mFlags.setBit(ActorData::Flag::RandomCreateNotRain);
        if (info->hasTag(iter, 0x1a0bce35))
            data->mFlags.setBit(ActorData::Flag::EnableRemainsScene);
        if (info->hasTag(iter, 0xa1c9da5d))
            data->mFlags.setBit(ActorData::Flag::EnemyOrNpc_DisableFlashback);
        if (info->hasTag(iter, 0x7c96f3df))
            data->mFlags.setBit(ActorData::Flag::EnableFlashback);
        if (info->hasTag(iter, 0x6308f367))
            data->mFlags.setBit(ActorData::Flag::IsGrassCut);
        if (info->hasTag(iter, 0x2f0b1b66)) {
            data->mActorFlags8.reset(ActorFlag8::MapPassive);
            data->mFlags.resetBit(ActorData::Flag::IsDynamicMapActor);
            data->mActorFlags8.reset(ActorFlag8::Flag1);
            data->mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
        }
        if (info->hasTag(iter, 0x3a9eeaa6))
            data->mFlags.setBit(ActorData::Flag::HasTag3A9EEAA6);
        if (info->hasTag(iter, 0xef748738))
            data->mFlags.setBit(ActorData::Flag::MessageDialogViewBoard);
        if (info->hasTag(iter, 0x8fda6cdd))
            data->mFlags.setBit(ActorData::Flag::IgnoreBoundingAtAreaCulling);
        if (info->hasTag(iter, 0x3528579))
            data->mFlags.resetBit(ActorData::Flag::EnableAreaCulling);
        if (info->hasTag(iter, 0x67353d1e))
            data->mFlags.setBit(ActorData::Flag::IgnoreIsHide);
        if (info->hasTag(iter, 0x4186e30f))
            data->mFlags.setBit(ActorData::Flag::SheikSensorTargetDeadOrAlive);
        if (info->hasTag(iter, 0x35b5afc9))
            data->mFlags.setBit(ActorData::Flag::EnemyHuge);
        if (info->hasTag(iter, 0x921c2372) || act::getZukanType(&iter) != act::ZukanType::Invalid)
            data->mFlags.setBit(ActorData::Flag::AllRadarOrZukanActor);
        if (info->hasTag(iter, 0xc2ac3213) || info->hasTag(iter, 0x35960905) ||
            info->hasTag(iter, 0x4806038d))
            data->mFlags.setBit(ActorData::Flag::HasStopTimerFlag);
    }

    if (profile_str == "EffectLocater")
        data->mActorFlags8.reset(ActorFlag8::MapPassive);
    if (name_str.startsWith("Obj_Tree"))
        data->mFlags.setBit(ActorData::Flag::IsObjTree);

    const char* y_limit_algorithm;
    if (info->getYLimitAlgorithm(&y_limit_algorithm, name) &&
        sead::SafeString(y_limit_algorithm) == "LimitYDiff")
        data->mFlags.setBit(ActorData::Flag::LimitYDiff);

    if (profile_str == "Enemy" || profile_str == "GelEnemy" || profile_str.findIndex("NPC") != -1 ||
        profile_str == "SandWorm" || profile_str == "Prey" || profile_str == "Dragon" ||
        profile_str.findIndex("Guardian") != -1) {
        data->mFlags.setBit(ActorData::Flag::NpcOrNonGanonAndNonGuardianEnemy);
        data->mFlags.setBit(ActorData::Flag::IgnoreBoundingAtAreaCulling);
    }
    if (profile_str == "Enemy" || profile_str == "GelEnemy")
        data->mFlags.setBit(ActorData::Flag::Enemy);
    if (name_str == "Enemy_Guardian_C")
        data->mFlags.setBit(ActorData::Flag::GuardianC);
    if (name_str == "Enemy_GanonBeast" || name_str.startsWith("Enemy_Guardian_A"))
        data->mFlags.resetBit(ActorData::Flag::NpcOrNonGanonAndNonGuardianEnemy);
    if (name_str.startsWith("EnemyLookTag") || name_str.startsWith("GrassCutTag") ||
        name_str.startsWith("DgnObj_DLC_IbutsuEXD_FirePillar_A_") ||
        name_str.findIndex("DungeonWater") != -1)
        data->mFlags.setBit(ActorData::Flag::EnemyLookOrGrassCutTagOrFirePillarOrDgnWater);
    if (profile_str == "SpotBgmTag" || profile_str == "SoundProxy" || profile_str == "Area" ||
        profile_str == "AirWall")
        data->mFlags.resetBit(ActorData::Flag::EnableAreaCulling);

    data->mLookAtOffsetY = info->getAdjustedLookAtOffsetY(name);
    data->mCursorOffsetY = info->getCursorOffsetY(name);
    data->mBoundingForTraverse = info->getBoundingForTraverse(name);
    data->mAabbNorm = info->getAabbNorm(name, true);

    sead::Vector3f aabb_min;
    sead::Vector3f aabb_max;
    if (info->getAAbbMinMax(name, &aabb_min, &aabb_max, true))
        data->mAabbMaxY = aabb_max.y;
    else
        data->mAabbMaxY = 0.0f;

    if (info->isHasFar(name))
        data->mFlags.setBit(ActorData::Flag::HasFar);
    if (name_str.startsWith("Enemy_Dragon"))
        data->mFlags.setBit(ActorData::Flag::Dragon);
    if (data->mActorFlags8.isOn(ActorFlag8::MapPassive) ||
        data->mActorFlags8.isOn(ActorFlag8::Flag1))
        data->mFlags.setBit(ActorData::Flag::MapPassiveOrFlag1);

    return mActorDataMapSize - 1;
}

bool PlacementActors::isAnyActorDataInUse() const {
    for (s32 i = 0; i < mActorData.size(); ++i) {
        if (mActorData[i].mState == 1)
            return true;
    }
    return false;
}

void PlacementActors::updateDeletedActorObjects() {
    const auto lock = sead::makeScopedLock(mMutex);

    for (s32 i = 0; i < s32(std::size(mDeletedActorObjs)); ++i) {
        Object* obj = mDeletedActorObjs[i];
        if (obj == nullptr)
            continue;

        if (!obj->shouldSkipSpawn()) {
            if (obj->getFlags0().isOn(Object::Flag0::StaticCompoundInstanceEnableRequested))
                PlacementMgr::instance()->disableObjStaticCompound_0(obj);
            PlacementMgr::instance()->auto4(obj, true);
        }

        mDeletedActorObjs[i] = nullptr;
    }
}

void PlacementActors::placeObject(Object* obj) {
    if (obj->getProc() != nullptr || obj->getFlags0().isOn(Object::Flag0::ActorSpawnRequested))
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
    obj->getFlags0().set(Object::Flag0::ActorSpawnPending);
    if (obj->getActorFlags8().isOn(ActorFlag8::MapPassive))
        obj->getFlags0().set(Object::Flag0::MapPassiveSpawnRequested);
    else
        obj->getFlags0().set(Object::Flag0::ActorSpawnRequested);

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
                    new_name, mDebugHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
            else
                created = mActorCreator->requestCreateMapActor(
                    scaled_name, mDebugHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
        } else {
            created = mActorCreator->requestCreateMapActor(
                scaled_name, mDebugHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
        }
    } else {
        auto* hm = uking::aoc::HardModeManager::instance();
        if (hm != nullptr && hm->checkFlag(uking::aoc::HardModeManager::Flag::EnableHardMode) &&
            hm->isHardModeChangeOn(
                uking::aoc::HardModeManager::HardModeChange::IsLastPlayHardMode)) {
            const char* new_name;
            if (hm->rankUpEnemy(data.mActorName, *obj, &new_name))
                created = mActorCreator->requestCreateMapActor(
                    new_name, mDebugHeap, &obj->getMubinIter(), obj, nullptr, 1, &pack);
            else
                created = mActorCreator->requestCreateMapActor(data.mActorName.cstr(), mDebugHeap,
                                                               &obj->getMubinIter(), obj, nullptr,
                                                               1, nullptr);
        } else {
            created = mActorCreator->requestCreateMapActor(
                data.mActorName.cstr(), mDebugHeap, &obj->getMubinIter(), obj, nullptr, 1, nullptr);
        }
    }

    if (created) {
        obj->getFlags0().reset(Object::Flag0::ActorSpawned);
        return true;
    }

    if (obj->getActorFlags8().isOn(ActorFlag8::MapPassive))
        obj->getFlags0().reset(Object::Flag0::MapPassiveSpawnRequested);
    else
        obj->getFlags0().reset(Object::Flag0::ActorSpawnRequested);
    obj->getFlags0().reset(Object::Flag0::ActorSpawnPending);
    return false;
}

bool PlacementActors::doSpawn(Object* obj, bool x, bool y) {
    ActorData& data = mActorData[obj->getActorDataIdx()];

    const char* profile;
    if (!act::InfoData::instance()->getActorProfile(&profile, data.mActorName.cstr()))
        return false;

    if (!data.mFlags.isOnBit(ActorData::Flag::MapActive) &&
        !obj->isEnemyOrNpcOrActiveOrMapPassive())
        return false;

    obj->getFlags0().change(Object::Flag0::SpawnDisabled, x);

    if (!y)
        return spawnActor(obj);

    if (obj->getLinkData() != nullptr && obj->getLinkData()->mGenGroup != nullptr)
        obj->spawnGenGroupActorsIfNeeded(obj);
    else
        spawnActor(obj);

    const auto& flags = obj->getFlags0();
    if (flags.isAnyOn(
            {Object::Flag0::MapPassiveSpawnRequested, Object::Flag0::ActorSpawnRequested}))
        return !flags.isOn(Object::Flag0::ActorSpawned);
    return false;
}

bool PlacementActors::spawnGenGroupActor(Object* obj, Object* group_obj) {
    const bool unset_flag = group_obj != obj;
    if (unset_flag && !obj->getFlags0().set(Object::Flag0::GenGroupSpawnInProgress))
        return false;

    // The original emits a discarded read of the flag word right after setting it; keep it.
    static_cast<void>(obj->getFlags0().isOn(Object::Flag0::GenGroupSpawnInProgress));

    bool result = false;
    if (obj->shouldSpawn()) {
        if (!obj->getActorFlags8().isOn(ActorFlag8::MapPassive)) {
            result = spawnActor(obj);
        } else {
            ActorData& data = mActorData[obj->getActorDataIdx()];
            const char* profile;
            if (act::InfoData::instance()->getActorProfile(&profile, data.mActorName.cstr()) &&
                (data.mFlags.isOnBit(ActorData::Flag::MapActive) ||
                 obj->isEnemyOrNpcOrActiveOrMapPassive())) {
                obj->getFlags0().reset(Object::Flag0::SpawnDisabled);
                result = spawnActor(obj);
            }
        }
    }

    if (unset_flag)
        obj->getFlags0().reset(Object::Flag0::GenGroupSpawnInProgress);

    return result;
}

void PlacementActors::threadSpawnGenGroupActors(const sead::Vector3f& pos,
                                                sead::PtrArray<Object>* objects) {
    PlacementMgr* mgr = PlacementMgr::instance();

    for (s32 i = 0; i < objects->size(); ++i) {
        if (mgr->mFlags.isOn(PlacementMgr::MgrFlag::Paused) ||
            mgr->mFlags.isOn(PlacementMgr::MgrFlag::StageResetInProgress))
            return;

        Object* obj = (*objects)[i];
        if (!obj->getFlags0().set(Object::Flag0::GenGroupSpawnInProgress))
            continue;

        if (obj->shouldSpawn()) {
            if (obj->shouldSpawnAtPosition(pos, nullptr, nullptr)) {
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

        obj->getFlags0().reset(Object::Flag0::GenGroupSpawnInProgress);
    }
}

void PlacementActors::rebuildTree(PlacementTree* tree) {
    // The tick readings only bracket the rebuild for timing purposes; their values are discarded.
    nn::os::GetSystemTick();

    tree->mLock.writeLock();
    tree->resetPlacementObjPtrs();
    mPreActorPool->addObjsToTree(tree);
    tree->mLock.writeUnlock();

    nn::os::GetSystemTick();

    PlacementMgr::instance()->mFlags.reset(PlacementMgr::MgrFlag::NeedsTreeRebuild);
    PlacementMgr::instance()->mFlags.set(PlacementMgr::MgrFlag::TreeReady);
}

void PlacementActors::createActorModel(ActorData* data) {
    if (!data->mActorFlags8.isOn(ActorFlag8::Flag1))
        return;

    data->mPlacementActor = new (mDebugHeap, 8) PlacementActor(data, mDebugHeap);

    const auto lock = sead::makeScopedLock(mEffectModelMutex);
    mActorModels.pushBack(data->mPlacementActor);
}

void PlacementActors::updateActorModels() {
    const auto lock = sead::makeScopedLock(mEffectModelMutex);

    for (PlacementActor& actor : mActorModels)
        actor.update();
}

// NON_MATCHING: codegen only: the compiler materialises the default colour components of the
// model info as immediates instead of loading them from the shared constant pool and assigns
// different registers to the effect and particle managers; the control flow and every call are
// identical.
void PlacementActors::createEffectModel(ActorData* data) {
    if (data->mEffectModel != nullptr)
        return;

    act::InfoData::ModelInfo info;
    act::InfoData::instance()->getModelInfo(data->mActorName.cstr(), info);
    if (info.bfres == nullptr)
        return;

    auto* model_res = sead::DynamicCast<res::ModelResource>(data->mResDerived.getResource());
    if (model_res == nullptr)
        return;

    auto* layout =
        reinterpret_cast<eft::VfxSystemLayout*>(gsys::ParticleMgr::instance()->getNnVfxSystem());
    data->mEffectModel = eft::System::instance()->getEffectModelMgr().entry(
        layout->mEffectModelHeap, nullptr, model_res, info.bfres);
}

void PlacementActors::releaseEffectModel(ActorData* data) {
    if (data->mEffectModel != nullptr) {
        eft::System::instance()->getEffectModelMgr().requestDeleteModel(nullptr,
                                                                        data->mEffectModel);
        eft::System::instance()->getEffectModelMgr().release(nullptr, data->mEffectModel);
        data->mEffectModel = nullptr;
    }

    if (data->mPlacementActor != nullptr) {
        {
            const auto lock = sead::makeScopedLock(mEffectModelMutex);
            mActorModels.erase(data->mPlacementActor);
        }

        delete data->mPlacementActor;
        data->mPlacementActor = nullptr;
    }
}

}  // namespace ksys::map
