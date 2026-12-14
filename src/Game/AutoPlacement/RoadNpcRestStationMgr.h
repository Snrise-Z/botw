#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadDelegateThread.h>

#include "Game/Actor/TravelerRoute.h"
#include "Game/AutoPlacement/AutoPlacementInfo.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace uking {

/// Manages the NPCs that are placed at the rest stations along the roads.
class RoadNpcRestStationMgr {
public:
    RoadNpcRestStationMgr();
    ~RoadNpcRestStationMgr();

    bool initPlacementInfo(sead::Heap* heap);
    void spawnNpcs();
    bool isCreating() const;
    void updateCreate();
    void calc();

    bool getPosByName(const sead::SafeString& name, sead::Vector3f* pos);

    void* getGetPosByNameDelegate() { return &mGetPosByNameDelegate; }

    /// An NPC that is assigned to a rest station.
    class Npc {
    public:
        enum Flag : u16 {
            Flag_Spawned = 1 << 0,
            Flag_HasPos = 1 << 3,
            Flag_IsCreating = 1 << 4,
            Flag_IsAssassin = 1 << 5,
            Flag_HorseNameDiff = 1 << 6,
            Flag_ForceRoute = 1 << 7,
        };

        void init(s32 index, AutoPlacementInfo* placement_info);
        bool checkSpawn(bool fast) const;
        bool calc(bool fast);
        void onActorEvent(ksys::act::Actor* actor, s32 event);
        void onActorCreated(ksys::act::BaseProc* proc);

        /* 0x000 */ ksys::act::BaseProcLink mProcLink;
        /* 0x010 */ sead::SafeString mName;
        /* 0x020 */ sead::Vector3f mPos;
        /* 0x030 */ TravelerRoute mRoute;
        /* 0x7e8 */ u16 mFlags = 0;
        /* 0x7ea */ u8 mIndex = 0xff;
        /* 0x7ec */ f32 mTraverseDistSq = 0.0;
        /* 0x7f0 */ s32 mAppearGameDataIdx = -1;
        /* 0x7f4 */ s32 mDeleteGameDataIdx = -1;
        /* 0x7f8 */ AutoPlacementInfo* mPlacementInfo = nullptr;
        /* 0x800 */ sead::Delegate2<Npc, ksys::act::Actor*, s32> mOnActorEventDelegate{
            this, &Npc::onActorEvent};
        /* 0x820 */ sead::Delegate1<Npc, ksys::act::BaseProc*> mOnActorCreatedDelegate{
            this, &Npc::onActorCreated};
    };
    KSYS_CHECK_SIZE_NX150(Npc, 0x840);

private:
    /// The handle and the NPC of the actor creation request that is currently in flight.
    struct CreateState {
        /* 0x00 */ ksys::act::BaseProcHandle mHandle;
        /* 0x10 */ Npc* mNpc = nullptr;
    };

    bool requestCreateNpcAtRestStation(CreateState* state, bool add_extra_params,
                                       const sead::Vector3f& rot, bool flag);

    /* 0x00000 */ sead::SafeArray<Npc, 45> mNpcs{};
    /* 0x17340 */ CreateState mCreate;
    /* 0x17358 */ bool mIsMainField = false;
    /* 0x17359 */ bool mIsFastMove = false;
    /* 0x1735c */ u32 mCreateCooldown = 0;
    /* 0x17360 */ AutoPlacementInfo mPlacementInfo;
    /* 0x178f0 */ sead::Delegate2R<RoadNpcRestStationMgr, const sead::SafeString&, sead::Vector3f*,
                                   bool>
        mGetPosByNameDelegate{this, &RoadNpcRestStationMgr::getPosByName};
};
KSYS_CHECK_SIZE_NX150(RoadNpcRestStationMgr, 0x17910);

}  // namespace uking
