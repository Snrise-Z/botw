#pragma once

#include <heap/seadExpHeap.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Container/LockFreeQueue.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class HavokAI;
class NavMeshBody;
class NavMeshBodyObstacleGenerator;
class NavMeshCharacter;
class NavMeshQueryRequest;

/// Pool of Havok AI work items that are pending processing by the nav-mesh system thread.
///
/// Items are handed over through several lock-free queues; the queues that have to be scanned
/// as a whole are additionally protected by a critical section. The pool owns the heap that the
/// queued objects are allocated from.
class NavMeshQueryRequestPool {
public:
    NavMeshQueryRequestPool(HavokAI* havokAI, sead::Heap* heap);
    ~NavMeshQueryRequestPool();

    bool submitQuery(NavMeshQueryRequest* request);
    void destroyQuery(NavMeshQueryRequest* request);
    void cancelQuery(NavMeshQueryRequest* request);

    sead::Heap* getHeap() const { return mHeap; }

private:
    HavokAI* mHavokAI;                                              // 0x000
    sead::CriticalSection mCharactersCS;                            // 0x008
    sead::CriticalSection mCharacterRegistrationsCS;                // 0x048
    sead::CriticalSection mBodiesCS;                                // 0x088
    sead::CriticalSection mGeneratorsCS;                            // 0x0c8
    util::LockFreeQueue<NavMeshCharacter> mCharacters;              // 0x108
    util::LockFreeQueue<NavMeshCharacter> mCharacterTransforms;     // 0x120
    util::LockFreeQueue<NavMeshCharacter> mCharacterRegistrations;  // 0x138
    util::LockFreeQueue<NavMeshBody> mBodies;                       // 0x150
    util::LockFreeQueue<NavMeshBodyObstacleGenerator> mGenerators;  // 0x168
    util::LockFreeQueue<NavMeshQueryRequest> mQueryRequests;        // 0x180
    NavMeshQueryRequest* mCurrentRequest = nullptr;                 // 0x198
    sead::ExpHeap* mHeap;                                           // 0x1a0
};

KSYS_CHECK_SIZE_NX150(NavMeshQueryRequestPool, 0x1a8);

}  // namespace ksys::phys
