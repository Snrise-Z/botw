#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <new>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadDelegateThread.h>

#include "Game/AutoPlacement/AutoPlacement.h"
#include "Game/AutoPlacement/AutoPlacementInfo.h"
#include "Game/AutoPlacement/RoadNpcRestStationMgr.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/StatisticsMgr.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Thread;
}  // namespace sead

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking {

class AutoPlacement;

class AutoPlacementMgr {
    SEAD_SINGLETON_DISPOSER(AutoPlacementMgr)
public:
    AutoPlacementMgr();
    virtual ~AutoPlacementMgr();

    bool addCreator(ksys::act::Actor* actor, const sead::SafeString& actor_name, s32 count,
                    bool is_box);
    void removeCreator(ksys::act::Actor* actor);

    bool auto9();
    bool auto2(const sead::SafeString& name, const sead::Vector3f& pos);
    bool auto0(const sead::Vector3f& pos, u32 placement_type);
    bool auto11(const sead::Vector3f& pos);
    bool isNonAutoPlacement(const sead::Vector3f& pos, bool check_one_hit_obliterator);

    /// Returns whether @a pos is inside one of the areas that auto placement must avoid.
    bool isPosInNonAutoPlacementArea(const sead::Vector3f& pos, bool check_one_hit_obliterator);

    /// Returns the depth of the water at @a pos.
    f32 queryWaterDepth(const sead::Vector3f& pos);

    /// An actor that is held back by the manager so it is not unloaded while it is being placed.
    class HeldActor {
    public:
        HeldActor() : mDelegate(this, &HeldActor::onActorEvent) {}

        // 0x000000710065a020
        void onActorEvent(ksys::act::Actor* actor, s32 event);

    private:
        friend class AutoPlacementMgr;

        /* 0x00 */ ksys::act::Actor* mActor{};
        /* 0x08 */ AutoPlacement* mPlacement{};
        /* 0x10 */ s32 mPlacementId{};
        /* 0x14 */ s16 mGroupIdx{};
        /* 0x18 */ sead::Delegate2<HeldActor, ksys::act::Actor*, s32> mDelegate;
    };
    KSYS_CHECK_SIZE_NX150(HeldActor, 0x38);

    void threadFn(sead::Thread* thread, s64 message);
    void actorCreateCallback(ksys::act::Actor* actor);
    bool doSpawn(AutoPlacement* placement, u16 group_idx, s32 placement_type);
    s32 invoked3(s32 event);
    f32 invoked4(const AutoPlacementInfo::Area* area);
    void preCalc();
    void stopThread();

    void cmd1();
    void cmd2_a();
    void cmd2_b();
    void cmd2_c();
    void cmd3();

    bool init(sead::Heap* heap);

    /// The player position the manager last placed actors around.
    const sead::Vector3f& getPrevCell() const { return mPrevCell; }

private:
    /// An auto placement that is only used while a nearby actor is being loaded.
    struct NearbyPlacement {
        NearbyPlacement() { new (mPlacementStorage) AutoPlacement(); }

        AutoPlacement& placement() { return *reinterpret_cast<AutoPlacement*>(mPlacementStorage); }

        /* 0x00 */ u64 mFlag{};
        /* 0x08 */ sead::SafeString mName;
        /* 0x18 */ u8 _18[0x40];
        /* 0x58 */ alignas(8) u8 mPlacementStorage[0x8b08];
        /* 0x8b60 */ u16 _8b60{};
        /* 0x8b62 */ u16 mIndex{};
        /* 0x8b64 */ u8 _8b64[4];
    };
    KSYS_CHECK_SIZE_NX150(NearbyPlacement, 0x8b68);

    void destroyNearbyPlacements();

    /* 0x00028 */ sead::DelegateThread* mThread{};
    /* 0x00030 */ sead::Delegate2<AutoPlacementMgr, sead::Thread*, s64> mThreadDelegate{
        this, &AutoPlacementMgr::threadFn};
    /* 0x00050 */ sead::Atomic<u32> mState{};
    /* 0x00054 */ u8 mJobsQueued{};
    /* 0x00058 */ HeldActor mHeldActors[300];
    /* 0x041f8 */ AutoPlacement mAutoPlacements[10];
    /* 0x05b048 */ u32 mNumValues = 7;
    /* 0x05b050 */ u16* mValues{};
    /* 0x05b058 */ sead::SafeArray<ksys::act::BaseProcHandle, 8> mHandles;
    /* 0x05b0d8 */ sead::CriticalSection mCS;
    /* 0x05b118 */ NearbyPlacement mNearbyPlacements[32];
    /* 0x171e18 */ sead::Vector3f mCell;
    /* 0x171e24 */ sead::Vector3f mPrevCell;
    /* 0x171e30 */ AutoPlacement* mCurrentPlacement{};
    /* 0x171e38 */ HeldActor* mHeldActor{};
    /* 0x171e40 */ u16 mHeldActorGroupIdx{};
    /* 0x171e42 */ u8 mPlacementCellX = 0xFF;
    /* 0x171e43 */ u8 mPlacementCellY = 0xFF;
    /* 0x171e44 */ u8 _1e44 = 1;
    /* 0x171e45 */ u8 mbNeedsSpawnInfoRebuild = 0;
    /* 0x171e46 */ u8 _1e46 = 0;
    /* 0x171e47 */ u8 _1e47 = 0;
    /* 0x171e48 */ sead::Atomic<s32> mRefCount{};
    /* 0x171e4c */ u32 _1e4c = 0;
    /* 0x171e50 */ u32 _1e50 = 0;
    /* 0x171e54 */ u32 _1e54 = 0;
    /* 0x171e58 */ u32 _1e58 = 0;
    /* 0x171e5c */ u32 _1e5c = 0;
    /* 0x171e60 */ u32 _1e60 = 0;
    /* 0x171e64 */ u32 _1e64 = 0;
    /* 0x171e68 */ u32 _1e68 = 0;
    /* 0x171e6c */ u16 _1e6c = 0;
    /* 0x171e6e */ u8 _1e6e = 0;
    /* 0x171e70 */ sead::PtrArrayImpl mPtrArrays[8];
    /* 0x171ef0 */ AutoPlacementInfo mNonAutoPlacementInfo{"NonAutoPlacement", 7,
                                                           sNonAutoPlacementAreaNames};
    /* 0x172480 */ RoadNpcRestStationMgr mRoadNpcRestStationMgr;
    /* 0x189d90 */ sead::Delegate1<AutoPlacementMgr, ksys::act::Actor*> mActorCreateCallback{
        this, &AutoPlacementMgr::actorCreateCallback};
    /* 0x189db0 */ ksys::StatisticsMgr::Stats* mWaterDepthStats =
        ksys::StatisticsMgr::instance()->getStatsPointer("water_depth");
    /* 0x189db8 */ ksys::StatisticsMgr::Stats* mForestDensityStats =
        ksys::StatisticsMgr::instance()->getStatsPointer("forest_density");
    /* 0x189dc0 */ ksys::StatisticsMgr::Stats* mRouteDistanceStats =
        ksys::StatisticsMgr::instance()->getStatsPointer("route_distance");
    /* 0x189dc8 */ ksys::StatisticsMgr::Stats* mAutoPlacementForbidStats =
        ksys::StatisticsMgr::instance()->getStatsPointer("autoplacement_forbid");
    /* 0x189dd0 */ ksys::StatisticsMgr::Stats* mWaterDistanceStats =
        ksys::StatisticsMgr::instance()->getStatsPointer("water_distance");
    /* 0x189dd8 */ sead::Delegate1R<AutoPlacementMgr, s32, s32> mInvoker3{
        this, &AutoPlacementMgr::invoked3};
    /* 0x189df8 */ sead::Delegate1R<AutoPlacementMgr, const AutoPlacementInfo::Area*, f32>
        mInvoker4{this, &AutoPlacementMgr::invoked4};
    /* 0x189e18 */ sead::Delegate<AutoPlacementMgr> mPreCalcDelegate{this,
                                                                     &AutoPlacementMgr::preCalc};
};
KSYS_CHECK_SIZE_NX150(AutoPlacementMgr, 0x189e38);

}  // namespace uking
