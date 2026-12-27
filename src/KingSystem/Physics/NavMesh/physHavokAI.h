#pragma once

#include <Havok/AI/World/hkaiWorldListener.h>
#include <Havok/Common/Base/Container/Array/hkArray.h>
#include <Havok/Common/Base/Memory/Router/hkMemoryRouter.h>
#include <Havok/Common/Base/Object/hkBaseObject.h>
#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadEvent.h>
#include "KingSystem/Physics/NavMesh/physNavMeshLineOfSightRequest.h"
#include "KingSystem/Utils/Types.h"

class hkaiNavMeshInstance;
class hkaiWorld;

namespace ksys::phys {

class HavokAINavMeshChangeTracker;
class NavMeshBodyObstacleGenerator;
class NavMeshCharacter;
class NavMeshLoadMgr;
class NavMeshQueryRequest;
class NavMeshQueryRequestPool;
class NavMeshQueryResult;
class NavMeshResource;
class NavMeshSystemThread;
struct NavMeshLineOfSightResult;

/// The Havok AI system singleton. Manages the Havok navigation mesh worlds used by the game.
class HavokAI {
    SEAD_SINGLETON_DISPOSER(HavokAI)

public:
    HavokAI();
    virtual ~HavokAI();

    // TODO: implement. Postponed because it needs the Havok class-ID registry singleton that the
    // init sequence registers its classes with, and the exact hkaiWorldCinfo layout (whose stub
    // was dropped with this task).
    void init(sead::Heap* heap);
    void finalize();

    void startNavMeshSystemThread();
    void sendStepMessageToNavMeshSysThread(f32 dt);

    void step(f32 dt);

    bool submitQuery(NavMeshQueryRequest* request);
    void destroyQuery(NavMeshQueryRequest* request);
    void releaseQuery(NavMeshQueryRequest* request);

    NavMeshQueryRequestPool* getQueryRequestPool() const { return mQueryRequestPool; }
    NavMeshLoadMgr* getNavMeshLoadMgr() const { return mNavMeshLoadMgr; }

    /// Registers @a character with the nav mesh system so that it is processed.
    void registerCharacter(NavMeshCharacter* character);
    /// Unregisters @a character from the nav mesh system.
    void unregisterCharacter(NavMeshCharacter* character);
    /// Resets @a character's search result and registers it with the nav mesh system.
    void resetSearchResultAndRegisterCharacter(NavMeshCharacter* character);

    /// Synchronously queries the nav mesh for a clear line of sight to @a target, writing the
    /// resolved position to @a hit_pos when the query succeeds. @a result is optional and is
    /// filled in with the raw query result when it is not null.
    bool queryNavMeshLineOfSight(sead::Vector3f* hit_pos, const sead::Vector3f& target,
                                 f32 tolerance, void* result);

    /// Queries the nav mesh for a clear line of sight from @a pos to @a target within
    /// @a tolerance, writing the resolved position to @a pos. The returned object can be used to
    /// check whether the query succeeded.
    NavMeshQueryResult queryNavMeshLineOfSight(sead::Vector3f* pos, const sead::Vector3f& target,
                                               f32 tolerance);

    /// Tests one path for a character (0x7100f86324). The result pointer may be null.
    bool queryNavMeshLineOfSight(NavMeshCharacter* character,
                                 const NavMeshLineOfSightRequest& request,
                                 NavMeshLineOfSightResult* result);

    /// Listener attached to a Havok AI world that forwards world events to HavokAI.
    class WorldListener : public hkaiWorldListener {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(WorldListener)

        explicit WorldListener(HavokAI* havokAI) : mHavokAI(havokAI) {}
        ~WorldListener() override = default;

    private:
        HavokAI* mHavokAI;  // 0x8
    };

private:
    friend class NavMeshQueryResult;

    /// A manual-reset event paired with a counter that tracks how many operations are
    /// currently in flight. The event starts out signalled.
    struct StepEvent {
        StepEvent() { mEvent.setSignal(); }

        sead::Event mEvent{true};  // 0x0
        u32 mCount = 0;            // 0x30
    };

    hkaiWorld* mWorld = nullptr;                                 // 0x28
    hkaiWorld* mVolumeWorld = nullptr;                           // 0x30
    NavMeshSystemThread* mNavMeshSystemThread = nullptr;         // 0x38
    NavMeshQueryRequestPool* mQueryRequestPool = nullptr;        // 0x40
    NavMeshLoadMgr* mNavMeshLoadMgr = nullptr;                   // 0x48
    sead::CriticalSection mCS;                                   // 0x50
    StepEvent mStepEvent0;                                       // 0x90
    StepEvent mStepEvent1;                                       // 0xc8
    sead::OffsetList<NavMeshCharacter> mCharacters;              // 0x100
    sead::OffsetList<NavMeshResource> mResources;                // 0x118
    sead::OffsetList<NavMeshBodyObstacleGenerator> mGenerators;  // 0x130
    hkArray<hkaiNavMeshInstance*> mNavMeshes;                    // 0x148
    WorldListener mWorldListener;                                // 0x158
    HavokAINavMeshChangeTracker* mNavMeshChangeTracker;          // 0x168
    f32 mStepTime;                                               // 0x170
    u32 mStepCounter;                                            // 0x174
};
KSYS_CHECK_SIZE_NX150(HavokAI, 0x178);

}  // namespace ksys::phys
