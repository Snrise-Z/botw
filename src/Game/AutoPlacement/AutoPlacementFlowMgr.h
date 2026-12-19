#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <evfl/Flowchart.h>
#include <evfl/Query.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/StatisticsMgr.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class AutoPlacement;

/// Allocates memory for the event flow library from the heap passed as user data.
void* autoPlacementBfevflAlloc(size_t size, size_t alignment, void* userdata);
/// Releases memory allocated by autoPlacementBfevflAlloc.
void autoPlacementBfevflFree(void* ptr, void* userdata);

struct AutoPlacementFlowRes {
    /// Storage for the actor names listed in the flow. While a name is referenced from mNames the
    /// node is reinterpreted as a sead::SafeString; otherwise mNext links it into the free list.
    struct Name {
        Name* mNext;
        const char* mString;
    };

    struct NamePool {
        NamePool();

        sead::PtrArray<sead::SafeString> mNames;  // 0x110
        Name* mFree = nullptr;                    // 0x120
        Name* _128 = nullptr;                     // 0x128
        Name mNodes[32];                          // 0x130
        sead::SafeString* mBuffer[32];            // 0x330
    };

    ~AutoPlacementFlowRes();

    bool load(s32 idx, sead::Heap* heap);
    void start(AutoPlacement* placement, const char* unit_name, const u16* spawn_location);

    ksys::res::Handle handle;              // 0x000
    sead::SafeString evfl_name;            // 0x050
    evfl::FlowchartContext flowchart_ctx;  // 0x060
    AutoPlacement* placement = nullptr;    // 0x0f0
    sead::SafeString unit_name;            // 0x0f8
    s8 idx = -1;                           // 0x108
    s8 placement_type = 0;                 // 0x109
    u16 spawn_location = 0;                // 0x10a
    NamePool mNamePool;                    // 0x110
};
KSYS_CHECK_SIZE_NX150(AutoPlacementFlowRes, 0x430);

/// Flow action that stores the "Category" parameter in the item-use field of the placement.
void apActionEquipCategory(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
/// Flow action without parameters; it only marks itself as finished.
void apActionUnknown(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
/// Flow query that checks the ground normal of the active raycast against the "Angle" parameter.
int apQueryGroundNorm(const evfl::QueryArg& arg);
/// Flow query that returns the index of the ground material in the ground material name table.
int apQueryGroundMat(const evfl::QueryArg& arg);
/// Flow query that checks the forest density at the query position against the "Rate" parameter.
int apQueryTreeRate(const evfl::QueryArg& arg);
/// Flow query that checks the ground height against the "Height" parameter.
int apQueryPosHeight(const evfl::QueryArg& arg);
/// Flow query that checks whether the query position is under water deeper than "Depth".
int apQueryWaterDepth(const evfl::QueryArg& arg);
/// Flow query that checks the route distance at the query position against "Distance".
int apQueryRouteDistance(const evfl::QueryArg& arg);
/// Flow query that checks the grass height against the "Height" parameter.
int apQueryGrassHeight(const evfl::QueryArg& arg);
/// Flow query that returns whether the query position is under water; records the underwater state.
int apQueryWaterSurface(const evfl::QueryArg& arg);
/// Flow query that returns whether the player is riding a horse.
int apQueryPlayerRideHorse(const evfl::QueryArg& arg);
/// Flow query that compares the "ActorName" parameter with the flow's unit name.
int apQueryEcoAreaActorName(const evfl::QueryArg& arg);
/// Flow query that returns the index of the water sub material.
int apQueryWaterSubMat(const evfl::QueryArg& arg);
/// Flow query that reads a boolean game data flag named by the "Label" parameter.
int apQueryCheckGameData(const evfl::QueryArg& arg);
/// Flow query that checks a pouch item counter against the "Count" parameter.
int apQueryCheckPouchItemCount(const evfl::QueryArg& arg);
/// Flow query that checks the value of the "Actor" item against the "Count" parameter.
int apQueryCheckPouchItemCountFromActor(const evfl::QueryArg& arg);
/// Flow query that returns the current time type.
int apQueryCheckTimeType(const evfl::QueryArg& arg);
/// Flow query that checks the distance to a rail against the "Distance" parameter.
int apQueryRailDistance(const evfl::QueryArg& arg);
/// Flow query that checks the distance to water at the query position against "Distance".
int apQueryWaterDistance(const evfl::QueryArg& arg);
/// Flow query that returns whether the query position lies on a nav mesh face.
int apQueryNavMeshFace(const evfl::QueryArg& arg);
/// Fallback flow query handler.
int apQueryUnknown(const evfl::QueryArg& arg);

/// Queries the grid cell indices of @a pos in the field grid. The indices are clamped to the grid.
void getFieldGridIndexFromPos(s32* out_x, s32* out_y, const sead::Vector3f* pos);

inline AutoPlacementFlowRes::NamePool::NamePool() {
    for (int i = 0; i < 31; ++i)
        mNodes[i].mNext = &mNodes[i + 1];
    mNodes[31].mNext = nullptr;

    mFree = &mNodes[0];
    _128 = &mNodes[0];
    mNames.setBuffer(32, mBuffer);
}

inline AutoPlacementFlowRes::~AutoPlacementFlowRes() {
    flowchart_ctx.Clear();

    for (s32 i = 0; i < mNamePool.mNames.size(); ++i) {
        sead::SafeString* name = mNamePool.mNames[i];
        name->~SafeStringBase<char>();
        reinterpret_cast<Name*>(name)->mNext = mNamePool.mFree;
        mNamePool.mFree = reinterpret_cast<Name*>(name);
    }
    mNamePool.mNames.clear();

    handle.unloadAndResetUnitDeferredUnload();
}

class AutoPlacementFlowMgr {
    SEAD_SINGLETON_DISPOSER(AutoPlacementFlowMgr)
public:
    AutoPlacementFlowMgr();
    ~AutoPlacementFlowMgr();

    void init(sead::Heap* heap);
    void loadEventFlows();
    bool resAreReady();

    /// Empty finalisation step, run after resAreReady() confirmed that the event flows loaded.
    void finalizeBootup();

    AutoPlacementFlowRes* getResource1(s32 idx);
    AutoPlacementFlowRes* getResource2(s32 idx);

    AutoPlacementFlowRes* getFlow(const sead::SafeString& actor_name, bool near_flow);

private:
    sead::Heap* mHeap;
    sead::SafeArray<AutoPlacementFlowRes, 10> mFlowArray;
    sead::SafeArray<AutoPlacementFlowRes, 7> mFlowNearArray;
};

}  // namespace uking
