#include "KingSystem/Physics/NavMesh/physHavokAI.h"

#include <Havok/AI/World/hkaiWorld.h>
#include "KingSystem/Physics/NavMesh/physHavokAINavMeshChangeTracker.h"
#include "KingSystem/Physics/NavMesh/physNavMeshLoadMgr.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/Physics/NavMesh/physNavMeshSystemThread.h"

namespace ksys::phys {

SEAD_SINGLETON_DISPOSER_IMPL(HavokAI)

// NON_MATCHING: clang merges the two adjacent 32-bit zero stores for mField170 and mField174
// into a single 64-bit store; the initialised value and resulting object state are identical.
HavokAI::HavokAI() : mWorldListener(this) {
    mField170 = 0;
    mField174 = 0;
    mCharacters.initOffset(0x98);
    mResources.initOffset(0x28);
    mGenerators.initOffset(0x88);
}

HavokAI::~HavokAI() {
    finalize();
}

void HavokAI::finalize() {
    mNavMeshes.clearAndDeallocate();

    mWorld2->removeReference();

    mWorld->removeListener(mNavMeshChangeTracker);
    mNavMeshChangeTracker->removeReference();

    delete mNavMeshLoadMgr;
    delete mQueryRequestPool;
    delete mNavMeshSystemThread;

    mWorld->removeListener(&mWorldListener);
    mWorld->removeReference();
}

void HavokAI::startNavMeshSystemThread() {
    mNavMeshSystemThread->start();
}

void HavokAI::sendStepMessageToNavMeshSysThread(f32 dt) {
    mNavMeshSystemThread->sendStepMessage(dt);
}

bool HavokAI::submitQuery(NavMeshQueryRequest* request) {
    return mQueryRequestPool->submitQuery(request);
}

void HavokAI::destroyQuery(NavMeshQueryRequest* request) {
    mQueryRequestPool->destroyQuery(request);
}

void HavokAI::releaseQuery(NavMeshQueryRequest* request) {
    mQueryRequestPool->cancelQuery(request);
}

}  // namespace ksys::phys
