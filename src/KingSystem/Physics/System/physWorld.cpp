#include "KingSystem/Physics/System/physWorld.h"
#include <thread/seadThread.h>

namespace ksys::phys {

World::World() = default;

// NON_MATCHING: register allocation; the original keeps the layer type in a callee-saved
// register across the critical section construction while we reload it from the argument.
World* World::create(const CreateArg& arg, sead::Heap* heap) {
    auto* world = new (heap) World;
    world->mLayerType = arg.layer_type;
    world->mContactListener = arg.contact_listener;
    world->mGroupFilter = arg.group_filter;

    havokThreadsStuff_0(world, heap);
    createHkpWorldStuff(world, arg, heap);
    return world;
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
