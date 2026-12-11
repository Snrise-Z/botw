#include "Game/UI/uiLowPrioThreadMgr.h"
#include <limits>
#include <mc/seadCoreInfo.h>
#include <thread/seadThreadUtil.h>
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/ManagedTaskHandle.h"

namespace uking::ui {

SEAD_SINGLETON_DISPOSER_IMPL(LowPrioThreadMgr)

LowPrioThreadMgr::~LowPrioThreadMgr() {
    mTaskThread->quitAndWaitDoneSingleThread(false);
    ksys::util::safeDelete(mTaskThread);
    ksys::util::safeDelete(mTaskMgr);

    for (s32 i = 0; i < cNumHandles; i++)
        ksys::util::safeDelete(mHandles[i]);
}

// NON_MATCHING: logic is identical; only a register-width move and the scheduling of a
// TaskThread::InitArg store differ (register allocation).
void LowPrioThreadMgr::start(const sead::SafeString& name, sead::Heap* heap, s32 core_id,
                             s32 priority) {
    mTaskMgr = new (heap) ksys::TaskMgr(heap);
    mTaskMgr->init<ksys::ManagedTask>(cNumHandles, heap);

    for (s32 i = 0; i < cNumHandles; i++)
        mHandles[i] = new (heap) ksys::ManagedTaskHandle();

    mTaskThread = new (heap) ksys::TaskThread(
        name, heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(priority),
        sead::MessageQueue::BlockType::Blocking, std::numeric_limits<s32>::max(), 0x100000, 32);

    ksys::TaskThread::InitArg arg;
    arg.num_lanes = 1;
    arg.batch_size = 1;
    arg.heap = heap;
    arg.queue = nullptr;

    mTaskThread->init(arg);
    mTaskThread->setAffinity(sead::CoreIdMask(static_cast<sead::CoreId>(core_id)));
    mTaskThread->start();
}

// NON_MATCHING: logic is identical; the handle search loop uses a different addressing mode
// and the TaskRequest flag stores are scheduled differently (register allocation).
ksys::ManagedTaskHandle* LowPrioThreadMgr::submitRequest(const Request& request) {
    ksys::ManagedTaskHandle* handle = nullptr;

    if (request.handle) {
        for (s32 i = 0; i < cNumHandles; i++) {
            if (mHandles[i] == request.handle) {
                handle = request.handle;
                break;
            }
        }
    }

    if (!handle) {
        for (s32 i = 0; i < cNumHandles; i++) {
            if (!mHandles[i]->isTaskAttached()) {
                handle = mHandles[i];
                break;
            }
        }
    }

    if (!handle)
        return nullptr;

    ksys::TaskRequest taskRequest;
    taskRequest.mSynchronous = false;
    taskRequest.mThread = mTaskThread;
    taskRequest.mDelegate = request.delegate;
    taskRequest.mUserData = request.user_data;
    taskRequest.mRemoveCallback = request.remove_callback;
    taskRequest.mPostRunCallback = request.post_callback;

    ksys::TaskMgrRequest mgrRequest;
    mgrRequest.task = request.task;
    mgrRequest.request = &taskRequest;
    mgrRequest.handle = handle;

    if (mTaskMgr->trySubmitRequest(mgrRequest))
        return handle;
    return nullptr;
}

void LowPrioThreadMgr::pause() {
    if (mTaskThread)
        mTaskThread->pause();
}

void LowPrioThreadMgr::resume() {
    if (mTaskThread)
        mTaskThread->resume();
}

void LowPrioThreadMgr::clearQueue() {
    if (mTaskThread)
        mTaskThread->clearQueue();
}

}  // namespace uking::ui
