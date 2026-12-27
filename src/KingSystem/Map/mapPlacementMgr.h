#pragma once

#include <container/seadObjArray.h>
#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadDelegateThread.h>
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapCell.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class GameToolBase;
class Task;
}  // namespace ksys

namespace gsys {
class ModelNW;
class ModelResource;
class ModelScene;
class ModelUnitCallbackArg;
}  // namespace gsys

namespace ksys::res {
class ModelResource;
}  // namespace ksys::res

namespace ksys::act {
class Actor;
class ActorCreator;
class ClusteredRenderer;
class InstParamPack;
class VillagerMgr;
}  // namespace ksys::act

namespace ksys::gfx {
class MassRenderer;
}

namespace ksys::tera {
class System;
}

namespace ksys::map {

class ActorData;
class MapProperties;
class Object;
class Placement18;
class PlacementMapMgr;
class PlacementTree;
class PlacementActors;
class Rail;
class RailConnectablePoint;
class RailPoint;

class PlacementMgr {
    SEAD_SINGLETON_DISPOSER(PlacementMgr)
    PlacementMgr();
    virtual ~PlacementMgr();

public:
    /// Objects collected by a traverse, grouped by the ActorFlag8 bit that is set on them (the
    /// first two groups are the pre-actors consumed by the mass renderer and the actors that are
    /// spawned directly).
    struct TraverseResults {
        sead::PtrArray<Object> pre_actors;
        sead::PtrArray<Object> actors;
        sead::PtrArray<Object> undispCutOrPreActorXLinkOrChemicalObjects;
        sead::PtrArray<Object> flag1Objects;
        sead::PtrArray<Object> canGetPouchObjects;
        sead::PtrArray<Object> hasCreateOrDeleteLinkObjects;
        sead::PtrArray<map::Object> dragon_item_drop_targets;
        sead::PtrArray<Object> treeOrBushObjects;
    };
    KSYS_CHECK_SIZE_NX150(TraverseResults, 0x80);

public:
    void releaseTree();
    void removeUnusedStaticActors();
    void resetRemovalState();
    void initClusteredRenderer();
    void auto0();
    bool auto1();
    void auto4(Object* obj, bool x);
    void disableObjStaticCompound(Object* obj);
    void disableObjStaticCompound_0(Object* obj);
    f32 getDispDistanceComplex(Object* obj);
    /// Returns the distance at which @a obj is deleted.
    f32 getDeleteDistance(Object* obj);
    /// Returns the load distance of @a obj plus ten units.
    f32 getLoadDistancePlus10(Object* obj);
    /// Returns the unit config name of @a obj stored in its BYAML data.
    const char* getEntryUnitConfigName(Object* obj);
    /// Returns whether @a obj was not visited by the most recent traverse (its id still belongs to
    /// an earlier traverse).
    bool wasNotVisitedByTraverse(const Object* obj) const;
    /// Returns whether @a obj must be skipped when the static compound entries of a map are
    /// assigned.
    bool isStaticCompoundRegistrationSkipped(const Object* obj) const;
    void calcMapCellFromPosition(const sead::Vector3f* pos, MapCell* cell);
    void printDebugInfo();
    /// Looks up the model of @a data, requests it from the resource system and marks the actor
    /// data as having requested its model load.
    void loadModel(ActorData* data);
    /// Unloads the static mubins of maps that are no longer in use and rebuilds the placement tree
    /// from the static objects that are still in use. Returns true once the maps were unloaded.
    bool unloadStaticMaps();
    /// Releases the resources held by @a data and decrements the loaded actor count.
    void releaseActorData(ActorData* data, bool unload_now);
    /// Builds the ModelNW of a pre-actor and registers it with the mass renderer.
    void createPreActorModel(gsys::ModelNW* model, const char* name, res::ModelResource* model_res,
                             s32 model_idx, const act::InfoData::ModelInfo& model_info,
                             u32 model_flags, ActorData* data);
    /// @return the index of the mass renderer's current draw buffer.
    s32 getMassRendererDrawIndex() const;
    /// Flushes the draw arrays of the mass renderer's and the placement navi's models.
    void flushMassRendererDrawArrays();
    /// Per-frame update of the placement areas around the player, the HKSC load statuses and the
    /// clustered renderer.
    void updateAreaMgr();
    void incrementCounter();
    void x();
    void auto5();
    /// Sets whether the placement thread drops the messages that are queued for it.
    void setThreadSuspended(bool suspended);
    /// Latches the night time division and marks the placement tree as ready to be traversed once
    /// night falls, so that night-only placement objects are picked up.
    void updateTimeDivisionFlags(bool is_night);
    /// Updates the clustered renderer around @a pos.
    void auto6(f32 dist, const sead::Vector3f& pos, bool x,
               sead::IDelegate1<const gsys::ModelUnitCallbackArg&>* callback);
    /// Requests a clustered renderer draw around @a pos, running @a callback for each of the
    /// renderer's model units.
    void requestClusteredRendererDraw(
        const sead::Vector3f& pos, f32 dist,
        sead::IDelegate1R<const gsys::ModelUnitCallbackArg&, bool>* callback);
    /// 0x71011eb428: visits clustered instances in intersecting cells, optionally filtering
    /// individual instances by their distance from pos.
    void requestClusteredRendererDraw(const sead::Vector3f& pos, f32 dist, bool check_distance,
                                      sead::IDelegate1R<void*, bool>* callback);
    /// 0x71011eb43c: returns the renderer's X and Z cell indices for a world position.
    void getClusterCell(sead::Vector2i* cell, const sead::Vector3f& pos) const;
    /// Requests a draw from the clustered renderer without letting it forward the draw request to
    /// its model.
    void clusteredRendererRequestDraw();
    /// Adds @a obj to the pre-actor result arrays of both traverse results.
    void insertTraverseResultPreActor(Object* obj);
    void auto16();
    bool someFlagCheck() const;
    /// Returns the rail connectable point closest to @a pos.
    RailConnectablePoint* findNearestRailPoint(const sead::Vector3f& pos, s32 max_ring_x,
                                               s32 max_ring_z);
    /// Returns the rail with the given unique name that has a point closest to @a pos.
    Rail* findRailByUniqueName(const sead::SafeString& name, const sead::Vector3f& pos);
    /// Returns a random point on a rail route whose route id contains @a route_id.
    RailPoint* findRandomRailPointForRouteId(const sead::SafeString& route_id);
    /// Returns a point of a rail route whose check point name contains @a name.
    RailPoint* findRailPointForCheckPointName(const sead::SafeString& name);
    /// Records @a obj as an object whose actor was removed.
    void addDeletedActorObject(Object* obj);

    /// Returns whether the static compound at @a pos has finished loading.
    bool isStaticCompoundReady(const sead::Vector3f* pos, bool check);

    /// Sets up the placement manager for a new stage: clamps @a pos, updates the placement tree
    /// index and the area manager and requests a traverse.
    void loadAllPreactors(const sead::Vector3f* pos, bool wait);
    /// Stubbed out in release builds.
    void stubbed();

    void threadFn(sead::Thread* thread, sead::MessageQueue::Element msg);

    void threadLoadUnloadCheck(s32 x, s32 y);
    void threadTraverse(s32 idx);
    void threadHandleChecksAndDirectActorGen(s32 idx);

    bool invoked1(Task* task);
    bool invoked2(void* arg);
    void invoked2_(void* arg);

    bool calcRemoveInnerData();
    void initBeforeStageGenB();
    void stopThreads();
    void stopThread();
    void createMapsAndInitAndStartPlacementThread(sead::Heap* heap, gsys::ModelScene* scene,
                                                  act::ActorCreator* actor_creator,
                                                  MapProperties* map_props,
                                                  const sead::Vector3f* pos, sead::Heap* debug_heap,
                                                  s32 num_objs);
    void initAndStartPlacementThread(PlacementActors* pa, PlacementMapMgr* mgr, Placement18* p18,
                                     sead::Heap* heap, gsys::ModelScene* scene,
                                     act::ActorCreator* actor_creator, MapProperties* map_props,
                                     const sead::Vector3f* pos, sead::Heap* debug_heap);

    /// Overall status of the placement manager's map streaming pipeline, as reported by
    /// uking::event::getPlacementMgrStatusStr.
    enum class Status : u32 {
        Idle = 0,
        WaitingForTraverseLockRelease = 1,
        WaitingForFirstTraverse = 2,
        WaitingForSecondTraverse = 3,
        WaitingForUnload = 4,
        WaitingForDirectActorGen = 5,
    };

    enum class MgrFlag {
        /// The placement tree is ready to be traversed.
        TreeReady = 0x1,
        /// Set while the placement thread is paused (e.g. while a stage is being unloaded).
        Paused = 0x2,
        /// Set while the placement thread is running a traverse job.
        TraverseInProgress = 0x4,
        /// Set while the placement thread is processing a message.
        ThreadBusy = 0x20,
        /// Set once a traverse has collected pre-actors; read by threadTraverse to derive the
        /// flags it passes to the placement tree traversal.
        PreActorsCollected = 0x10,
        /// Set while maps are being streamed in; actor generation is held back until it clears.
        LoadingMaps = 0x200,
        /// Set to keep the pre-actors of the previous traverse instead of clearing them before a
        /// new traverse.
        KeepPreActors = 0x2000,
        /// Set while the current time division is night (Night_A/Night_B); a change of day/night
        /// marks the placement tree as ready so that night-only objects are traversed again.
        NightTime = 0x4000,
        mDgnMerge = 0x1000,
        /// Set while the stage is being reset or torn down (stage unload, game over, player
        /// reset); placement actor generation is suppressed until it clears.
        StageResetInProgress = 0x10000,
        NeedsTreeRebuild = 0x20000,
        /// Set once a traverse has produced traversal results.
        DidTraverse = 0x400,
        /// Set when the placement sub-managers were created for the current stage; they are
        /// destroyed instead of being cleaned out when the stage is unloaded.
        DestroyManagers = 0x800,
        /// Set once the placement physics jobs have been run.
        PhysicsJobsRan = 0x40000,
        /// Set after a dynamic map has finished loading so that actor generation is deferred
        /// until the mass renderer has caught up.
        DynamicMapRenderPending = 0x80000,
        /// Set while actor generation is running during a reset, until the placement manager is
        /// ready again (mReadyFrameCount reaches 11).
        ActorGenerationInProgress = 0x800000,
        /// Set when a dynamic map has finished loading and the mass renderer must be refreshed.
        DynamicMapLoaded = 0x100000,
        /// Requests a mass renderer setup with the current traversal results.
        RequestMassRendererSetup = 0x200000,
        /// Requests a mass renderer update.
        RequestMassRendererUpdate = 0x400000,
        /// Set once a valid position has been passed to preCalc or loadAllPreactors; the area
        /// manager and villager updates are held back until then.
        StagePositionSet = 0x2000000,
        _1000000 = 0x1000000,
    };

    enum class MgrStaticFlags {
        debug = 0x1,
        DemoMode = 0x4,
        /// Set to make the placement thread ignore its queued messages.
        ThreadSuspended = 0x8,
        GrudgeMerge = 0x20,
    };

    /// Placement-manager state bits stored in mStateFlags.
    enum class StateFlag {
        /// Set once a traverse has produced traversal results.
        TraverseDone = 0x1,
        /// Set to suppress the mass renderer setup/update.
        MassRendererDisabled = 0x8,
    };

    bool isGrudgeMerge() const { return sFlags.isOn(MgrStaticFlags::GrudgeMerge); }

    static sead::TypedBitFlag<MgrStaticFlags, u16> sFlags;

    u32 _28;
    Status mStatus = Status::Idle;
    /// Step of the dynamic map load/unload check that runs alongside mStatus.
    u32 mLoadState = 0;

    u32 _34;                         // 0x34
    Object* mRegisteredObjects[32];  // 0x38
    s32 mNumRegisteredObjects;       // 0x138
    u32 _13c;                        // 0x13c
    sead::Delegate2<PlacementMgr, sead::Thread*, sead::MessageQueue::Element> mThreadParams;
    sead::DelegateThread* mThread;
    int mTraverseResultIdx;
    u16 mRequestedMsg = 0;

    sead::Vector3f mCameraPos{};
    sead::Vector3f mPlayerPos{};
    sead::Vector3f mPrevPlayerPos{};
    sead::ExpHeap* mDynamicHeap;
    sead::ExpHeap* mThreadHeap;
    sead::ExpHeap* mVillagerHeap;
    sead::ExpHeap* mTraverseResultHeap;
    void* mActorCreator;
    u32 mLoadedActorCount;
    ksys::tera::System* mTeraSystem;
    s32 mIntTime;
    f32 mTime;
    bool mTimeUpdated;

    s32 mMassMemoryUsage;
    s32 mClusteredMemoryUsage;
    u16 mNextObjectId;  // 0x1e4
    u16 _1e6;           // 0x1e6
    void* mDebugHeap;
    PlacementActors* mPlacementActors;

    /// Number of consecutive frames the placement manager has been fully ready. Reset to 0 while
    /// maps are loading, the placement thread is busy or the stage is being reset.
    s32 mReadyFrameCount;  // 0x1f8
    u32 _1fc;              // 0x1fc

    PlacementMapMgr* mPlacementMapMgr;  // 0x200
    Placement18* mPlacement18;          // 0x208
    sead::IDisposer* mPlacementObjs;    // 0x210
    act::VillagerMgr* mVillagerMgr;     // 0x218
    /// Cell id of the last position the placement areas were set up for.
    s32 mLastCellId;  // 0x220
    /// Y coordinate of the last position the placement areas were set up for.
    f32 mLastCellY;  // 0x224
    /// Counts down the frames until the static maps may be unloaded (see unloadStaticMaps).
    s32 mStaticMapUnloadTimer = 0;  // 0x228
    s32 mNumStaticObjs;             // 0x22c
    /// Number of actor data entries of the current stage.
    u32 mNumActorDataEntries;  // 0x230
    /// Position used for the static compound check of the current frame.
    sead::Vector3f mStaticCompoundCheckPos;  // 0x234
    /// Camera position the stage was loaded at.
    sead::Vector3f mStartCameraPos;  // 0x240
    u8 _24c[4];                      // 0x24c
    /// One-byte marker allocated from the debug heap and only freed on teardown.
    void* mDebugHeapMarker;  // 0x250
    /// Set while a valid traverse point list is available for the next traverse.
    u32 mTraversePointsValid;                 // 0x258
    sead::Vector3f* mTraversePointPositions;  // 0x260
    f32* mTraversePointDistances;             // 0x268
    f32 mTraversePointMaxDistance;            // 0x270
    s32 mNumTraversePoints;                   // 0x274

    /// Incremented by incrementCounter while a stage is unloaded.
    u32 mCounter;
    /// Player position that overrides the position passed to preCalc after a warp.
    sead::Vector3f mWarpPlayerPos;  // 0x27c
    /// Non-zero while preCalc should use mWarpPlayerPos instead of the real player position.
    s32 mWarpPlayerPosFrames;  // 0x288

    u32 mPreActorNumDone;
    u32 mLoadActorNumTotal;
    sead::Vector3f mPrevCameraPos{};
    f32 mDeltaCameraDistance;
    sead::FixedSafeString<256> mStr1;
    sead::FixedSafeString<256> mStr2;
    sead::FixedSafeString<256> mStr3;
    sead::CriticalSection mCS{};

    u64 mStartTick;
    u8 TEMP3[0x38];  // 0x638
    /// Y position used in place of the camera's Y when culling far models for a traverse point.
    f32 mTraverseCullY;      // 0x670
    bool mUseTraverseCullY;  // 0x674
    u8 _675[0xf];            // 0x675

    sead::TypedBitFlag<MgrFlag, sead::Atomic<u32>> mFlags;
    bool mThreadStarted = false;
    /// Set while the far model cull manager must be used to cull traverse results.
    bool mUseFarModelCullMgr = false;
    bool _68a = false;
    /// Bit 0: load StaticCompoundForAutoGenMU resources for dynamically loaded maps.
    u32 mAutoGenMUFlags;
    sead::TypedBitFlag<StateFlag, u32> mStateFlags;  // 0x690
    u32 mMessage = 0;
    u32 mJobType = 0;
    TraverseResults mTraverseResults[2];
    PlacementTree* mPlacementTree = nullptr;
    /// Placement tree cell index cached from the previous traverse.
    u32 mCachedTraverseTreeIndex;  // 0x7a8
    gfx::MassRenderer* mMassRenderer = nullptr;
    act::ClusteredRenderer* mClusteredRenderer = nullptr;
    ksys::GameToolBase* mPlacementNavi = nullptr;
    u32 mMassRendererReqCount = 0;
    u32 mMassRendererStatus = 0;

    sead::Delegate1R<PlacementMgr, Task*, bool> mInvoker;  // 0x7d0

    s32 mRemovalState = -1;  // 0x7f0
    u32 _7f4;                // 0x7f4

    sead::Delegate1R<PlacementMgr, void*, bool> mInvoker2;  // 0x7f8
};
KSYS_CHECK_SIZE_NX150(PlacementMgr, 0x818);
static_assert(offsetof(PlacementMgr, mThreadStarted) == 0x688);
static_assert(offsetof(PlacementMgr, mPlacementMapMgr) == 0x200);

/// Returns the traverse distance (scaled by `scale`) that is configured for the actor with the
/// specified name, or 0 if the actor is not known.
f32 getActorTraverseDist(const sead::SafeString& name, f32 scale);

}  // namespace ksys::map
