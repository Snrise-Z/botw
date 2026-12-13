#pragma once

#include <heap/seadExpHeap.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Container/LockFreeQueue.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class HavokAI;
class NavMeshQueryRequest;

/// Pool of nav-mesh query requests that are pending processing by the Havok AI system.
///
/// Requests are handed over through several lock-free queues, each protected by a critical
/// section. The pool owns the heap that query request objects are allocated from.
class NavMeshQueryRequestPool {
public:
    NavMeshQueryRequestPool(HavokAI* havokAI, sead::Heap* heap);
    ~NavMeshQueryRequestPool();

    bool submitQuery(NavMeshQueryRequest* request);
    void destroyQuery(NavMeshQueryRequest* request);
    void cancelQuery(NavMeshQueryRequest* request);

    sead::Heap* getHeap() const { return mHeap; }

private:
    HavokAI* mHavokAI;                               // 0x000
    sead::CriticalSection mCS1;                      // 0x008
    sead::CriticalSection mCS2;                      // 0x048
    sead::CriticalSection mCS3;                      // 0x088
    sead::CriticalSection mCS4;                      // 0x0c8
    util::LockFreeQueue<NavMeshQueryRequest> _108;   // 0x108
    util::LockFreeQueue<NavMeshQueryRequest> _120;   // 0x120
    util::LockFreeQueue<NavMeshQueryRequest> _138;   // 0x138
    util::LockFreeQueue<NavMeshQueryRequest> _150;   // 0x150
    util::LockFreeQueue<NavMeshQueryRequest> _168;   // 0x168
    util::LockFreeQueue<NavMeshQueryRequest> _180;   // 0x180
    NavMeshQueryRequest* mCurrentRequest = nullptr;  // 0x198
    sead::ExpHeap* mHeap;                            // 0x1a0
};

KSYS_CHECK_SIZE_NX150(NavMeshQueryRequestPool, 0x1a8);

}  // namespace ksys::phys
