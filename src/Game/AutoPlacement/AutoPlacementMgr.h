#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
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

/// Queries the given statistics at @a pos and returns the value, or 0 if the query failed.
f32 queryStatisticsRateAtPos(const sead::Vector3f& pos, ksys::StatisticsMgr::Stats*& stats);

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
    /// @a placement_type selects the area type bit to test.
    bool isPosInNonAutoPlacementArea(const sead::Vector3f& pos, s32 placement_type);

    /// Returns the placement type of the flow resource at @a idx.
    /// @param is_near whether the near (temporary) flow resources should be used.
    s32 getFlowResourcePlacementType(s32 idx, bool is_near);

    /// Returns whether the placement type of the flow resource at @a idx is currently suppressed.
    bool isSpawnTypeSuppressed(s32 idx, bool is_near);

    /// Adjusts the suppression hold count of the given placement type.
    /// The suppression timer is reset to five frames when @a increment is true.
    void changeStopCount(s32 idx, bool increment);

    /// Returns the depth of the water at @a pos.
    f32 queryWaterDepth(const sead::Vector3f& pos);

    /// Returns the distance to the nearest water at @a pos.
    f32 queryWaterDistance(const sead::Vector3f& pos);

    /// Returns whether the auto placement forbid grid cell containing @a pos is set.
    bool isGridCellBitSetAtPos(const sead::Vector3f& pos);

    /// Finds the spawnable group nearest to @a pos across all placements.
    PlacementGroup* findNearestSpawnableEntry(sead::Vector3f* out_pos, f32* out_distance,
                                              const sead::SafeString& name,
                                              const sead::Vector3f& pos);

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

    void calc();
    void updatePendingActorHandles();
    bool hasNearbyPlacedActorWithName(const sead::SafeString& name, const sead::Vector3f& pos);
    bool prepareSpawn(AutoPlacement* placement);

    void cmd1();
    void cmd2_a();
    void cmd2_b();
    void cmd2_c();
    void cmd3();

    bool init(sead::Heap* heap);

    /// The player position the manager last placed actors around.
    const sead::Vector3f& getPrevCell() const { return mPrevCell; }
    /// The grid cell position the manager currently places actors in.
    const sead::Vector3f& getCell() const { return mCell; }

    /// Forest density statistics used by the "TreeRate" placement query.
    ksys::StatisticsMgr::Stats*& getForestDensityStats() { return mForestDensityStats; }
    /// Route distance statistics used by the "RouteDistance" placement query.
    ksys::StatisticsMgr::Stats*& getRouteDistanceStats() { return mRouteDistanceStats; }

private:
    /// An auto placement that is only used while a nearby actor is being loaded.
    struct NearbyPlacement {
        NearbyPlacement() { new (mPlacementStorage) AutoPlacement(); }

        AutoPlacement& placement() { return *reinterpret_cast<AutoPlacement*>(mPlacementStorage); }

        /// The actor that created this nearby placement, or null if the slot is free.
        /* 0x00 */ ksys::act::Actor* mActor{};
        /* 0x08 */ sead::SafeString mName;
        /* 0x18 */ sead::Matrix34f mMtx;
        /* 0x48 */ sead::Vector3f mScale{};
        /* 0x54 */ s32 mIsBox{};
        /* 0x58 */ alignas(8) u8 mPlacementStorage[0x8b08];
        /// Number of actors to spawn through the nearby placement flow.
        /* 0x8b60 */ s16 mSpawnCount{};
        /// Set while the nearby placement is in use.
        /* 0x8b62 */ u8 mbActive{};
        /// Set once the nearby placement's spawn info has been built.
        /* 0x8b63 */ u8 mbSpawnInfoSet{};
        /* 0x8b64 */ u8 _8b64[4];
    };
    KSYS_CHECK_SIZE_NX150(NearbyPlacement, 0x8b68);

    void destroyNearbyPlacements();

    /* 0x00028 */ sead::DelegateThread* mThread{};
    /* 0x00030 */ sead::Delegate2<AutoPlacementMgr, sead::Thread*, s64> mThreadDelegate{
        this, &AutoPlacementMgr::threadFn};
    /* 0x00050 */ sead::Atomic<u32> mState{};
    /* 0x00054 */ u32 mJobsQueued{};
    /* 0x00058 */ HeldActor mHeldActors[300];
    /* 0x041f8 */ AutoPlacement mAutoPlacements[10];
    /* 0x05b048 */ u32 mNumValues = 7;
    /* 0x05b050 */ s16* mValues{};
    /* 0x05b058 */ sead::SafeArray<ksys::act::BaseProcHandle, 8> mHandles;
    /* 0x05b0d8 */ sead::CriticalSection mCS;
    /* 0x05b118 */ NearbyPlacement mNearbyPlacements[32];
    /* 0x171e18 */ sead::Vector3f mCell;
    /* 0x171e24 */ sead::Vector3f mPrevCell;
    /* 0x171e30 */ AutoPlacement* mCurrentPlacement{};
    /* 0x171e38 */ HeldActor* mHeldActor{};
    /* 0x171e40 */ s16 mHeldActorGroupIdx{};
    /* 0x171e42 */ u8 mPlacementCellX = 0xFF;
    /* 0x171e43 */ u8 mPlacementCellY = 0xFF;
    /// Counts down while spawning is throttled; refreshed when the frame rate is low.
    /* 0x171e44 */ u8 mSpawnCooldown = 1;
    /* 0x171e45 */ u8 mbNeedsSpawnInfoRebuild = 0;
    /// Set when the nearby placement slots need to be rebuilt.
    /* 0x171e46 */ u8 mbNeedsNearbyPlacementRebuild = 0;
    /// Set while pending actor creation handles are being updated.
    /* 0x171e47 */ u8 mbUpdatingPendingActorHandles = 0;
    /* 0x171e48 */ sead::Atomic<s32> mRefCount{};
    /// Reference counts that hold off the per-type spawn suppression timer.
    /* 0x171e4c */ sead::Atomic<u32> mStopCount[7]{};

public:
    /// Frames for which the corresponding auto placement type stays suppressed.
    /* 0x171e68 */ s8 mStopTimer[7]{};

private:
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
