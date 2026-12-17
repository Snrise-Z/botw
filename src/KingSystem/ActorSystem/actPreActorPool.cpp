#include "KingSystem/ActorSystem/actPreActorPool.h"

#include <basis/seadNew.h>
#include <new>

#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementTree.h"

namespace ksys::act {

void PreActorPool::initGroup(Group& g, s32 capacity, sead::Heap* heap) {
    auto* objects = new (heap, 8, std::nothrow) map::Object[capacity];
    if (!objects)
        return;

    g.mCapacity = capacity;
    g.mObjects = objects;
}

PreActorPool::PreActorPool(sead::Heap* heap, s32 num_objs) {
    if (num_objs >= 10001) {
        initGroup(mGroups[0], 80600, heap);

        s32 i = 0;
        do {
            ++i;
            initGroup(mGroups[i], 4100, heap);
        } while (i < 9);
    } else {
        if (num_objs > 0) {
            for (s32 i = 0; i < 2; ++i)
                initGroup(mGroups[i], num_objs, heap);
        }

        for (s32 i = 2; i < 10; ++i)
            initGroup(mGroups[i], 1, heap);
    }

    for (s32 i = 0; i < 10; ++i) {
        mGroups[i].mNumInUse = 0;
        mGroups[i].mMap = nullptr;
    }

    mHeap = heap;
}

PreActorPool::~PreActorPool() {
    for (s32 i = 0; i < 10; ++i) {
        Group& g = mGroups[i];
        if (g.mObjects) {
            delete[] g.mObjects;
            g.mObjects = nullptr;
            g.mCapacity = 0;
        }

        g.mNumInUse = 0;
    }
}

void PreActorPool::addObjsToTree(map::PlacementTree* tree) {
    for (s32 i = 0; i < 10; ++i) {
        Group& group = mGroups[i];
        for (s32 j = 0; j < group.mNumInUse; ++j) {
            // Out-of-range indices fall back to the first object, like every other accessor of the
            // group's object pool.
            map::Object* obj = static_cast<u32>(group.mCapacity) > static_cast<u32>(j) ?
                                   &group.mObjects[j] :
                                   group.mObjects;
            if (obj->getFlags0().isOn(map::Object::Flag0::StaticCompoundInstanceEnableRequested))
                tree->calledForPlaceActor1(obj);
        }
    }
}

}  // namespace ksys::act
