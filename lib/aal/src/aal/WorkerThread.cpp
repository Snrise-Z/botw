#include "aal/WorkerThread.h"

namespace aal {

WorkerThread::WorkerThread(const sead::SafeString& name, sead::Heap* heap, s32 priority,
                           s32 stack_size, s32 message_queue_size)
    : sead::Thread(name, heap, priority, sead::MessageQueue::BlockType::Blocking, 0x7fffffff,
                   stack_size, message_queue_size),
      mCurrentTask(nullptr) {}

WorkerThread::~WorkerThread() {
    if (!isDone())
        quitAndWaitDoneSingleThread(false);
}

bool WorkerThread::addTask(WorkerTask* task) {
    if (getState() == sead::Thread::State::cQuitting ||
        getState() == sead::Thread::State::cTerminated)
        return false;

    if (!sendMessage(reinterpret_cast<sead::MessageQueue::Element>(task),
                     sead::MessageQueue::BlockType::NonBlocking))
        return false;

    task->addRef();
    return true;
}

// NON_MATCHING: the original calls workerThreadProc_ on the current task without setting up
// its boolean argument, whereas this code passes an explicit false; the two produce equivalent
// behaviour and differ only in one redundant register initialisation.
void WorkerThread::calc_(sead::MessageQueue::Element msg) {
    if (mCurrentTask)
        mCurrentTask->workerThreadProc_(false);

    if (msg) {
        WorkerTask* task = reinterpret_cast<WorkerTask*>(msg);
        task->workerThreadProc_(getState() == sead::Thread::State::cQuitting);
        task->release();
    }

    if (mCurrentTask)
        mCurrentTask->audioFrameProcess_();
}

}  // namespace aal
