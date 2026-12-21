#include "KingSystem/System/Worker.h"

#include "KingSystem/Physics/System/physPhysicsMemSys.h"

namespace ksys {

Worker::Worker(sead::WorkerMgr* mgr, u32 num_jobs, s32 stack_size, s32 priority)
    : sead::Worker(mgr, num_jobs, stack_size, priority, "Worker") {}

Worker::~Worker() = default;

void Worker::requestFinish() {
    mMessageQueue.push(cMsg_Shutdown, sead::MessageQueue::BlockType::Blocking);
    sead::Thread::quit(false);
}

void Worker::calc_(sead::MessageQueue::Element msg) {
    if (msg == cMsg_Shutdown) {
        if (mHavokJobState != -1)
            phys::PhysicsMemSys::instance()->destroyThread(nullptr, false);
        mFlags |= cFlag_Shutdown;
    } else {
        if (mHavokJobState == -1) {
            mFlags &= ~cFlag_RunJobs;
            mHavokJobState = phys::PhysicsMemSys::instance()->runJobsMaybe(getName()) & 1;
        }

        if (msg == sead::Worker::cMsg_Process)
            proc_();
    }
}

void Worker::proc_() {
    sead::Worker::proc_();
}

}  // namespace ksys
