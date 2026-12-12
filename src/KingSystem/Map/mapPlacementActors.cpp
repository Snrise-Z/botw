#include "KingSystem/Map/mapPlacementActors.h"

#include <basis/seadNew.h>
#include <cstring>
#include <new>
#include <time/seadTickTime.h>
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectGenGroup.h"
#include "KingSystem/Map/mapObjectLink.h"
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

}  // namespace ksys::map
