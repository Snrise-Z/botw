#include "KingSystem/Physics/System/physWorld.h"
#include <Havok/Common/Base/System/Info/hkHardwareInfo.h>
#include <Havok/Common/Base/Thread/Job/Queue/hkJobQueue.h>
#include <thread/seadThread.h>
#include "KingSystem/Physics/System/physHavokWorkerThreadPool.h"

namespace ksys::phys {

World::World() = default;

// NON_MATCHING: register allocation and instruction scheduling; the original keeps the layer type
// in a callee-saved register across the critical section construction while we reload it from the
// argument, and it initialises the two trailing word members separately.
World* World::create(const CreateArg& arg, sead::Heap* heap) {
    auto* world = new (heap) World;
    world->mLayerType = arg.layer_type;
    world->mContactListener = arg.contact_listener;
    world->mGroupFilter = arg.group_filter;

    havokThreadsStuff_0(world, heap);
    createHkpWorldStuff(world, arg, heap);
    return world;
}

// NON_MATCHING: register allocation and instruction scheduling; the original also materialises an
// extra address constant for the Havok worker thread pool's name string before the constructor
// call.
void havokThreadsStuff_0(World* world, sead::Heap* heap) {
    const int num_hardware_threads = hkHardwareInfo::calcNumHardwareThreads();

    hkCpuThreadPoolCinfo cinfo;
    cinfo.m_numThreads = num_hardware_threads - 1;
    cinfo.m_threadStackSize = 0x20000;
    cinfo.m_threadPriority = 1000000;

    auto* thread_pool =
        static_cast<HavokWorkerThreadPool*>(heap->tryAlloc(sizeof(HavokWorkerThreadPool), 0x10));
    new (thread_pool) HavokWorkerThreadPool(&cinfo, world->mLayerType, "Physics");
    world->mThreadPool = thread_pool;

    hkJobQueueHwSetup hw_setup;
    hw_setup.m_numJobTypes = 0xf;
    hw_setup.m_numHardwareThreads = num_hardware_threads;

    auto* job_queue = static_cast<hkJobQueue*>(heap->tryAlloc(sizeof(hkJobQueue), 0x10));
    new (job_queue) hkJobQueue(&hw_setup);
    world->mJobQueue = job_queue;
}

void World::lockCS(const char* description, int unk, bool only_lock_if_needed) {
    if (only_lock_if_needed) {
        const auto* thread = sead::ThreadMgr::instance()->getCurrentThread();
        if (thread->getPriority() <= sead::Thread::cDefaultPriority + 1)
            return;
    }

    mCS.lock();
}

void World::unlockCS(const char* description, int unk, bool only_lock_if_needed) {
    if (only_lock_if_needed) {
        const auto* thread = sead::ThreadMgr::instance()->getCurrentThread();
        if (thread->getPriority() <= sead::Thread::cDefaultPriority + 1)
            return;
    }

    mCS.unlock();
}

}  // namespace ksys::phys
