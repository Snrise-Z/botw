#include "KingSystem/Map/mapActorPreLoadMgr.h"

#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"

namespace ksys::map {

SEAD_SINGLETON_DISPOSER_IMPL(ActorPreLoadMgr)

// NON_MATCHING: the two pool buffer addresses are materialized with immediates instead of a
// shared temporary, so one fewer callee-saved register is used. Behaviour is identical.
ActorPreLoadMgr::ActorPreLoadMgr()
    : mRunTaskDelegate(this, &ActorPreLoadMgr::runTask),
      mTaskPostRunCallback(this, &ActorPreLoadMgr::taskPostRunCallback) {}

ActorPreLoadMgr::~ActorPreLoadMgr() {
    for (ActorPreLoadTask& task : mTaskPool.mTasks) {
        if (task.mState != ActorPreLoadTask::State::Uninitialized && task.mRefCount != 0) {
            task.mRefCount = 0;
            task.unload();
        }
    }
}

bool ActorPreLoadMgr::runTask(void* arg) {
    auto* task = static_cast<ActorPreLoadTask*>(arg);
    if (!sead::IsDerivedFrom<ActorPreLoadTask>(task))
        return false;

    task->run();
    return true;
}

// NON_MATCHING: the truncation in the state range check is constant-folded into a 16-bit
// addition instead of a subtraction followed by a mask; scheduling also differs.
void ActorPreLoadMgr::taskPostRunCallback(TaskPostRunResult* result,
                                          const TaskPostRunContext& context) {
    auto* task = static_cast<ActorPreLoadTask*>(context.mUserData);
    if (!sead::IsDerivedFrom<ActorPreLoadTask>(task))
        return;

    const bool needs_update = task->mNeedsUpdate;
    task->mNeedsUpdate = false;
    if (!needs_update || context.mUserData == nullptr) {
        task->mTaskHandle.finalize();
        return;
    }

    LowPrioThreadMgr::Request request;
    request.try_submit = false;
    request.flags = 6;
    request.delegate = &mRunTaskDelegate;
    request.user_data = task;
    request.remove_callback = nullptr;
    request.post_callback = &mTaskPostRunCallback;
    request.task = static_cast<ManagedTask*>(context.mTask);
    request.mgr = nullptr;
    request.handle = &task->mTaskHandle;
    u16 state = static_cast<u16>(task->mState);
    state -= 2;
    request.lane_id = state < 3 ? 2 : 1;

    frm::submitLowPriorityRequest(request);
    result->setResult(true);
}

void ActorPreLoadMgr::preloadActorMaybe(Request* request, const sead::SafeString& name) {
    const s32 num_names = request->mNumNames;
    for (s32 i = 0; i < num_names; ++i) {
        if (request->mNames[i] == name)
            return;
    }

    if (num_names < Request::cNumNames && !request->mLocked) {
        request->mNames[request->mNumNames] = name;
        ++request->mNumNames;
    }
}

// NON_MATCHING: the two adjacent callback stores are merged and the store order differs.
void ActorPreLoadMgr::makeTaskMaybe(const sead::SafeString& name) {
    ActorPreLoadTask* existing = nullptr;
    for (ActorPreLoadTask& task : mTaskPool.mTasks) {
        if (task.mState == ActorPreLoadTask::State::Uninitialized)
            continue;
        if (name == task.mActorName) {
            existing = &task;
            break;
        }
    }

    if (existing) {
        ++existing->mRefCount;
        return;
    }

    ActorPreLoadTask* task = ActorPreLoadTaskMgr::makeTaskMaybe();
    if (!task)
        return;
    if (!task->init(name))
        return;

    LowPrioThreadMgr::Request request;
    request.try_submit = false;
    request.lane_id = 1;
    request.flags = 6;
    request.delegate = &mRunTaskDelegate;
    request.user_data = task;
    request.remove_callback = nullptr;
    request.post_callback = &mTaskPostRunCallback;
    request.task = nullptr;
    request.mgr = nullptr;
    request.handle = &task->mTaskHandle;

    frm::submitLowPriorityRequest(request);
}

}  // namespace ksys::map
