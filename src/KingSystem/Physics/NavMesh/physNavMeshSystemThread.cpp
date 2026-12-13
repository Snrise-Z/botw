#include "KingSystem/Physics/NavMesh/physNavMeshSystemThread.h"

#include <mc/seadCoreInfo.h>
#include <thread/seadMessageQueue.h>
#include <thread/seadThreadUtil.h>
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/System/physPhysicsMemSys.h"

namespace ksys::phys {

// NON_MATCHING: the two member stores are scheduled before the vtable pointer stores, whereas the
// original keeps them after; the same stores are performed and the function has the same size.
NavMeshSystemThread::NavMeshSystemThread(HavokAI* havokAI, sead::Heap* heap)
    : sead::Thread("NavMeshSystemThread", heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
                   sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x80000, 2) {
    mHavokAI = havokAI;
    mStepTime = 0.0f;
    mPaused = false;

    sead::CoreIdMask affinity;
    affinity.setOn(sead::CoreId::cSub1);
    setAffinity(affinity);

    // "init"
    sendMessage(0x696e6974, sead::MessageQueue::BlockType::NonBlocking);
}

void NavMeshSystemThread::calc_(sead::MessageQueue::Element msg) {
    if (msg == 0x696e6974) {  // "init"
        PhysicsMemSys::instance()->runJobsMaybe("navmesh_system");
        return;
    }

    if (mPaused)
        return;

    const f32 dt = mStepTime;
    mStepTime = 0.0f;
    if (dt > 0.0f)
        mHavokAI->step(dt);
}

}  // namespace ksys::phys
