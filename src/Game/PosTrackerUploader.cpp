#include "Game/PosTrackerUploader.h"

#include <basis/seadNew.h>
#include <cstring>
#include <heap/seadHeap.h>
#include <nn/diag.h>
#include <nn/nifm.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"

namespace uking {

PosTrackerUploader::NexThread::~NexThread() = default;

void PosTrackerUploader::NexThread::calc_(sead::MessageQueue::Element msg) {
    const bool isNetworkAvailable = nn::nifm::IsNetworkAvailable();

    {
        const auto lock = sead::makeScopedLock(mCS);
        mIsNetworkAvailable = isNetworkAvailable;
    }

    sead::Thread::sleep(mSleepSpan);
}

PosTrackerUploader::~PosTrackerUploader() {
    ksys::util::safeDeleteHeap(mNexHeap);
    ksys::util::deallocateObjectUnsafe(mNexMemory);
    ksys::util::safeDeleteHeap(mCurlHeap);
}

SEAD_SINGLETON_DISPOSER_IMPL(PosTrackerUploader)

// NON_MATCHING: the success return value and the interval store are emitted in the opposite order.
bool PosTrackerUploader::initHeaps(sead::Heap* heap, s32 interval_hours) {
    mNexHeap = sead::ExpHeap::tryCreate(0x100000, "NexHeap", heap, 8,
                                        sead::Heap::cHeapDirection_Forward, true);
    if (!mNexHeap)
        return false;

    mNexMemory = static_cast<u8*>(heap->tryAlloc(0x600000, 0x1000));
    if (mNexMemory) {
        mCurlHeap = sead::ExpHeap::tryCreate(0x100000, "CurlHeap", heap, 8,
                                             sead::Heap::cHeapDirection_Forward, true);
        if (mCurlHeap) {
            mUploadIntervalHours = interval_hours;
            return true;
        }

        heap->free(mNexMemory);
        mNexMemory = nullptr;
    }

    mNexHeap->destroy();
    mNexHeap = nullptr;
    return false;
}

void* PosTrackerUploader::curlMalloc(size_t size) {
    return sInstance->mCurlHeap->alloc(size);
}

void PosTrackerUploader::curlFree(void* ptr) {
    sInstance->mCurlHeap->free(ptr);
}

void* PosTrackerUploader::curlRealloc(void* ptr, size_t size) {
    return sInstance->mCurlHeap->tryRealloc(ptr, size, 0);
}

// NON_MATCHING: the inlined string-length scan is laid out differently.
char* PosTrackerUploader::curlStrdup(const char* str) {
    const sead::SafeString string(str);
    const s32 len = string.calcLength() + 1;
    char* copy = static_cast<char*>(sInstance->mCurlHeap->alloc(len));
    std::memcpy(copy, str, len);
    return copy;
}

// NON_MATCHING: the heap pointer and allocation size are kept in different registers.
void* PosTrackerUploader::curlCalloc(size_t count, size_t size) {
    if (count > 0xfffffffe || size >> 32) {
        nn::diag::detail::AbortImpl("", "", "", 0);
        // The declaration is missing the noreturn attribute.
        __builtin_unreachable();
    }
    void* ptr = sInstance->mCurlHeap->alloc(count * size, 8);
    std::memset(ptr, 0, count * size);
    return ptr;
}

s32 PosTrackerUploader::getStatus() {
    const auto lock = sead::makeScopedLock(mCallbackCS);
    if (mCallback)
        return 1;
    return mStatus;
}

// NON_MATCHING: adjacent request fields are merged into wider stores.
bool PosTrackerUploader::queueUpload() {
    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            return false;
        if (mStatus == 1)
            return false;
    }

    mTaskDelegate.bind(this, &PosTrackerUploader::doUpload);
    mStatus = 1;

    ksys::LowPrioThreadMgr::Request request;
    request.try_submit = false;
    request.lane_id = 1;
    request.user_data = nullptr;
    request.remove_callback = nullptr;
    request.post_callback = nullptr;
    request.task = nullptr;
    request.mgr = nullptr;
    request.handle = nullptr;
    request.flags = 4;
    request.delegate = &mTaskDelegate;

    if (ksys::frm::submitLowPriorityRequest(request))
        return true;

    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }
    return false;
}

// NON_MATCHING: the token buffer and account ID are assigned different stack slots.
bool PosTrackerUploader::doUpload(void*) {
    if (!initNexThread())
        return false;

    bool result = false;
    if (doUpload1()) {
        char token[0xc00];
        std::memset(token, 0, sizeof(token));
        nn::account::NetworkServiceAccountId id{};
        if (loadNetworkServiceAccountIdToken(token, &id, token) && doUpload2(id, token) &&
            doUpload3() && doUpload4()) {
            {
                const auto lock = sead::makeScopedLock(mNexCS);
                {
                    const auto lock = sead::makeScopedLock(mCallbackCS);
                    mStatus = 3;
                    mCallback = nullptr;
                }
                mUploadDone = true;
            }
            result = true;
        }
    }

    if (!result) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }

    return result;
}

// NON_MATCHING: adjacent request fields are merged into wider stores.
bool PosTrackerUploader::queueCleanUp() {
    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            return false;
        if (mStatus == 1)
            return false;
    }

    {
        const auto lock = sead::makeScopedLock(mNexCS);
        mUploadDone = false;
    }

    mTaskDelegate.bind(this, &PosTrackerUploader::doCleanUp);
    mStatus = 1;

    ksys::LowPrioThreadMgr::Request request;
    request.try_submit = false;
    request.lane_id = 1;
    request.user_data = nullptr;
    request.remove_callback = nullptr;
    request.post_callback = nullptr;
    request.task = nullptr;
    request.mgr = nullptr;
    request.handle = nullptr;
    request.flags = 4;
    request.delegate = &mTaskDelegate;

    if (ksys::frm::submitLowPriorityRequest(request))
        return true;

    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }
    return false;
}

// NON_MATCHING: the upload result is folded into the status and return value with a
// conditional increment instead of branches.
bool PosTrackerUploader::doCleanUp(void*) {
    const bool result = cleanUpNex();
    nn::nifm::CancelNetworkRequest();

    {
        const auto lock = sead::makeScopedLock(mNexCS);
        NexThread* thread = mNexThread;
        _f4 = 0;
        {
            const auto lock = sead::makeScopedLock(thread->mCS);
            thread->mIsNetworkAvailable = false;
        }
    }

    finalizeNex();

    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (result) {
            mStatus = 3;
            mCallback = nullptr;
            return true;
        }
        mStatus = 2;
        mCallback = nullptr;
    }

    return false;
}

}  // namespace uking
