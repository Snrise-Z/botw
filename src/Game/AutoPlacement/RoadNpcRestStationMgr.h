#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// Manages the NPCs that are placed at the rest stations along the roads.
class RoadNpcRestStationMgr {
public:
    RoadNpcRestStationMgr();
    ~RoadNpcRestStationMgr();

    bool initPlacementInfo(sead::Heap* heap);
    void spawnNpcs();

    /// The delegate that looks up a rest station's position by name.
    void* getGetPosByNameDelegate() { return &mGetPosByNameDelegate; }

    /// An NPC that is assigned to a rest station.
    class Npc {
    public:
        ksys::act::BaseProcLink mProcLink;  // 0x0
        u8 _10[0x840 - sizeof(mProcLink)];
    };
    KSYS_CHECK_SIZE_NX150(Npc, 0x840);

private:
    // The class has not been decompiled yet; only the size and the getPosByName delegate are known.
    u8 _0[0x178f0];
    void* mGetPosByNameDelegate;  // 0x178f0
    u8 _178f8[0x17910 - 0x178f8];
};
KSYS_CHECK_SIZE_NX150(RoadNpcRestStationMgr, 0x17910);

}  // namespace uking
