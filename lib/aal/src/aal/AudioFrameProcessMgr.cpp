#include "aal/AudioFrameProcessMgr.h"

#include <cstddef>
#include "nn/atk/detail/SoundThread.h"

namespace aal {

AudioFrameProcessMgr* AudioFrameProcessMgr::sInstance = nullptr;

AudioFrameProcessMgr::AudioFrameProcessMgr() {
    mNodeOffset = offsetof(IAudioFrameProcess, mListNode);
    sInstance = this;
}

AudioFrameProcessMgr::~AudioFrameProcessMgr() {
    mCriticalSection.lock();
    clear();
    if (mIsRegistered)
        nn::atk::detail::driver::SoundThread::GetInstance()->ClearSoundFrameUserCallback();
    mCriticalSection.unlock();
    sInstance = nullptr;
}

bool AudioFrameProcessMgr::addProcess(IAudioFrameProcess* process) {
    if (getNode_(process)->isLinked())
        return false;

    mCriticalSection.lock();
    if (!mIsRegistered) {
        nn::atk::detail::driver::SoundThread::GetInstance()->RegisterSoundFrameUserCallback(
            audioFrameCallback_, reinterpret_cast<u64>(this));
    }

    pushBack(getNode_(process));
    mCriticalSection.unlock();
    return true;
}

void AudioFrameProcessMgr::removeProcess(IAudioFrameProcess* process) {
    if (!getNode_(process)->isLinked())
        return;

    mCriticalSection.lock();
    erase(getNode_(process));
    if (mCount == 0 && mIsRegistered)
        nn::atk::detail::driver::SoundThread::GetInstance()->ClearSoundFrameUserCallback();
    mCriticalSection.unlock();
}

// NON_MATCHING: the original keeps the node offset in a register across the virtual call and
// carries a process-based induction variable; ours is lowered to a node-based iteration. This only
// affects register allocation and loop strength reduction.
void AudioFrameProcessMgr::audioFrameCallback_(u64 arg) {
    auto* mgr = reinterpret_cast<AudioFrameProcessMgr*>(arg);
    if (!mgr)
        return;

    mgr->mCriticalSection.lock();
    for (auto* process = mgr->getProcess_(mgr->mStartEnd.next());
         process != mgr->getProcess_(&mgr->mStartEnd);
         process = mgr->getProcess_(mgr->getNode_(process)->next())) {
        process->audioFrameProcess_();
    }
    mgr->mCriticalSection.unlock();
}

}  // namespace aal
