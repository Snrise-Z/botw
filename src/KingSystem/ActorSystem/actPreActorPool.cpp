#include "KingSystem/ActorSystem/actPreActorPool.h"

#include <basis/seadNew.h>
#include <new>

#include "KingSystem/Map/mapObject.h"

namespace ksys::act {

void PreActorPool::initGroup(Group& g, s32 capacity, sead::Heap* heap) {
    auto* objects = new (heap, 8, std::nothrow) map::Object[capacity];
    g.mCapacity = capacity;
    g.mObjects = objects;
}

// NON_MATCHING: the allocation sizes, group capacities and object construction are identical; only
// the fixed capacities are recomputed after constructing the objects instead of being kept live
// across the constructors, and the loop that fills groups 1-9 is rotated differently.
PreActorPool::PreActorPool(sead::Heap* heap, s32 num_objs) {
    if (num_objs >= 10001) {
        initGroup(mGroups[0], 80600, heap);

        for (s32 i = 1; i < 10; ++i)
            initGroup(mGroups[i], 4100, heap);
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

}  // namespace ksys::act
