#pragma once

#include <container/seadOffsetList.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {
class RayCastForRequest;
}

namespace ksys::act {

class Actor;

/// Tracks the villagers that are eligible to be managed by the villager AI system.
class VillagerMgr {
public:
    VillagerMgr(const sead::Vector3f& pos);
    virtual ~VillagerMgr();

    void init(sead::Heap* heap);
    bool registerActor(Actor* actor);
    void unregisterActor(Actor* actor);
    /// Updates the position of @a actor on the nav mesh after it was registered as a villager.
    void updateVillagerPositionMaybe(Actor* actor, bool force);

private:
    static constexpr s32 cNumEntries = 10;

    struct Entry {
        u32 id;
        phys::RayCastForRequest* request;
    };

    /* 0x08 */ sead::OffsetList<Actor> mActors;
    /* 0x20 */ s32 mNumEntries = 0;
    /* 0x28 */ Entry* mEntries = nullptr;
    /* 0x30 */ sead::CriticalSection mCS;
    /* 0x70 */ sead::Vector3f mPosition;
    /* 0x7c */ f32 _7c = 0;
    /* 0x80 */ sead::BitFlag8 mFlags;
    /* 0x88 */ phys::LayerMaskBuilder mLayerMaskBuilder;
    /* 0xa0 */ Actor* mLastVillager = nullptr;
    /* 0xa8 */ s32 _a8 = 0;
};
KSYS_CHECK_SIZE_NX150(VillagerMgr, 0xb0);

}  // namespace ksys::act
