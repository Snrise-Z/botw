#include "aal/MemoryPoolManager.h"

#include <cstddef>

#include <nn/atk/detail/HardwareManager.h>
#include <nn/atk/detail/Util.h>
#include <nn/audio.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>

#include "aal/MemoryPool.h"

namespace aal {

MemoryPoolManager::MemoryPoolManager() : mMaxNum(0) {
    mFreeList.setWork(mWork, cMemoryPoolEntrySize, cNumMemoryPoolMax);
    mMaxNum = cNumMemoryPoolMax;

    mAttachRequestList.initOffset(offsetof(MemoryPool, mListNode));
    mReleaseRequestList.initOffset(offsetof(MemoryPool, mListNode));
}

MemoryPoolManager::~MemoryPoolManager() {}

void MemoryPoolManager::requestAttachMemoryPool(MemoryPool* pool) {
    if (pool == nullptr)
        return;

    mCriticalSection.lock();
    mAttachRequestList.pushBack(pool);
    mCriticalSection.unlock();
}

void MemoryPoolManager::requestAttachMemoryPool(MemoryPool* pool, void* memory, u64 size) {
    if (pool == nullptr)
        return;

    pool->mMemory = memory;
    pool->mSize = size;

    mCriticalSection.lock();
    mAttachRequestList.pushBack(pool);
    mCriticalSection.unlock();
}

// NON_MATCHING: the compiler allocates the iterated pool and the request-list end sentinel to the
// opposite registers, and it duplicates the critical-section unlock for the true and false results
// while the original keeps a single unlock and combines two result flags with an OR. Every call,
// list operation and result is identical.
bool MemoryPoolManager::requestDetachMemoryPool(MemoryPool* pool) {
    if (pool == nullptr)
        return false;

    mCriticalSection.lock();

    bool result = true;
    bool found = false;
    for (MemoryPool& p : mAttachRequestList) {
        if (&p == pool) {
            mAttachRequestList.erase(pool);
            found = true;
            break;
        }
    }

    if (!found && !pool->mListNode.isLinked() && pool->mMemoryPoolHandle != nullptr) {
        if (nn::audio::IsMemoryPoolAttached(pool->getMemoryPoolType()) &&
            nn::audio::RequestDetachMemoryPool(pool->getMemoryPoolType()))
            mReleaseRequestList.pushBack(pool);
        else
            result = false;
    }

    mCriticalSection.unlock();
    return result;
}

// NON_MATCHING: the compiler allocates the iterated pool and the request-list end sentinel to the
// opposite registers only; every other instruction is identical.
void MemoryPoolManager::waitForDetachMemoryPool(MemoryPool* pool) {
    if (pool == nullptr)
        return;

    mCriticalSection.lock();

    for (MemoryPool& p : mAttachRequestList) {
        if (&p == pool) {
            mAttachRequestList.erase(pool);
            mCriticalSection.unlock();
            return;
        }
    }

    mCriticalSection.unlock();

    if (!nn::audio::IsMemoryPoolAttached(pool->getMemoryPoolType()))
        return;
    if (!nn::audio::RequestDetachMemoryPool(pool->getMemoryPoolType()))
        return;

    nn::atk::detail::driver::HardwareManager* hardwareManager =
        nn::atk::detail::Util::Singleton<nn::atk::detail::driver::HardwareManager>::GetInstance();

    // The renderer configuration is fetched alongside the initialised flag.
    bool initialized = hardwareManager->isInitialized();
    nn::audio::AudioRendererConfig* config = &hardwareManager->getAudioRendererConfig();
    if (!initialized)
        return;

    do {
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(5));
    } while (nn::audio::IsMemoryPoolAttached(pool->getMemoryPoolType()));

    nn::audio::ReleaseMemoryPool(config, pool->getMemoryPoolType());
}

void MemoryPoolManager::flushMemoryPoolAcquireRequest() {
    mCriticalSection.lock();

    if (!mAttachRequestList.isEmpty()) {
        nn::atk::detail::driver::HardwareManager* hardwareManager =
            nn::atk::detail::Util::Singleton<
                nn::atk::detail::driver::HardwareManager>::GetInstance();

        // The renderer configuration is fetched alongside the initialised flag.
        bool initialized = hardwareManager->isInitialized();
        nn::audio::AudioRendererConfig* config = &hardwareManager->getAudioRendererConfig();
        if (initialized) {
            const auto attachEnd = mAttachRequestList.robustEnd();
            for (auto it = mAttachRequestList.robustBegin(); it != attachEnd; ++it) {
                MemoryPool* pool = &*it;

                if (nn::audio::AcquireMemoryPool(config, pool->getMemoryPoolType(), pool->mMemory,
                                                 pool->mSize)) {
                    if (nn::audio::RequestAttachMemoryPool(pool->getMemoryPoolType()))
                        pool->mAttached = true;
                }

                mAttachRequestList.erase(pool);
            }
        }
    }

    mCriticalSection.unlock();
}

void MemoryPoolManager::flushMemoryPoolReleaseRequest() {
    mCriticalSection.lock();

    if (!mReleaseRequestList.isEmpty()) {
        nn::atk::detail::driver::HardwareManager* hardwareManager =
            nn::atk::detail::Util::Singleton<
                nn::atk::detail::driver::HardwareManager>::GetInstance();

        // The renderer configuration is fetched alongside the initialised flag.
        bool initialized = hardwareManager->isInitialized();
        nn::audio::AudioRendererConfig* config = &hardwareManager->getAudioRendererConfig();
        if (initialized) {
            const auto releaseEnd = mReleaseRequestList.robustEnd();
            for (auto it = mReleaseRequestList.robustBegin(); it != releaseEnd; ++it) {
                MemoryPool* pool = &*it;

                if (!nn::audio::IsMemoryPoolAttached(pool->getMemoryPoolType())) {
                    // Refresh the pool's bookkeeping before handing it back to the renderer.
                    nn::audio::GetMemoryPoolAddress(pool->getMemoryPoolType());
                    nn::audio::GetMemoryPoolSize(pool->getMemoryPoolType());
                    nn::audio::ReleaseMemoryPool(config, pool->getMemoryPoolType());
                    mReleaseRequestList.erase(pool);
                }
            }
        }
    }

    mCriticalSection.unlock();
}

}  // namespace aal
