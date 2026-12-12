#include "KingSystem/Physics/System/physWorld.h"
#include <thread/seadThread.h>

namespace ksys::phys {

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
