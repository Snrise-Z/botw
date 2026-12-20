#include "Game/PosTrackerUploader.h"

#include <basis/seadNew.h>
#include <cstring>
#include <heap/seadHeap.h>
#include <nn/diag.h>
#include <nn/nifm.h>
#include <nn/socket.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"

extern "C" {
void curl_global_cleanup();
int curl_global_init_mem(long flags, void* (*malloc)(size_t), void (*free)(void*),
                         void* (*realloc)(void*, size_t), char* (*strdup)(const char*),
                         void* (*calloc)(size_t, size_t));
}

namespace nn::nex {
const char* g_LoginServiceName = "9ca481ef";
}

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

void PosTrackerUploader::calc() {
    if (!mNexCS.tryLock())
        return;

    if (mNgsFacade)
        nn::nex::Scheduler::getInstance()->Dispatch(0xffffffff, 0);

    if (mUploadDone) {
        NexThread* thread = mNexThread;
        thread->mCS.lock();
        const bool isNetworkAvailable = thread->mIsNetworkAvailable;
        thread->mCS.unlock();

        const bool isConnected = mNgsFacade->IsConnected().IsSuccess();
        if (!isNetworkAvailable || !isConnected) {
            mUploadDone = false;
            if (mProtocolCallContext->mState == 1)
                mProtocolCallContext->Cancel();
            {
                const auto lock = sead::makeScopedLock(mCallbackCS);
                mStatus = 2;
                mCallback = nullptr;
            }
        }
    }

    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            (this->*mCallback)();
    }

    if (mNgsFacade)
        nn::nex::Scheduler::getInstance()->Dispatch(0xffffffff, 0);

    mNexCS.unlock();
}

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
        mIsNetworkAvailable = false;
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

bool PosTrackerUploader::doUpload1() {
    nn::nifm::SubmitNetworkRequest();

    if (nn::nifm::IsNetworkRequestOnHold()) {
        s32 i = 0;
        while (true) {
            if (i++ > 0x31)
                return false;
            sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));
            if (!nn::nifm::IsNetworkRequestOnHold())
                break;
        }
    }

    if (!nn::nifm::IsNetworkAvailable())
        return false;

    {
        const auto lock = sead::makeScopedLock(mNexCS);
        NexThread* thread = mNexThread;
        mIsNetworkAvailable = true;
        {
            const auto lock = sead::makeScopedLock(thread->mCS);
            thread->mIsNetworkAvailable = true;
        }
    }

    return true;
}

bool PosTrackerUploader::finalizeNex() {
    {
        const auto lock = sead::makeScopedLock(mNexCS);
        if (mNexThread) {
            mNexThread->quitAndDestroySingleThread(false);
            delete mNexThread;
            mNexThread = nullptr;
        }

        delete mProtocolCallContext;
        mProtocolCallContext = nullptr;

        delete mNgsFacade;
        mNgsFacade = nullptr;
    }

    nn::nex::GlobalVariables::ReleaseInstance();
    curl_global_cleanup();
    nn::socket::Finalize();

    return true;
}

void* PosTrackerUploader::nexMalloc(size_t size) {
    return sInstance->mNexHeap->alloc(size, 8);
}

void PosTrackerUploader::nexFree(void* ptr) {
    sInstance->mNexHeap->free(ptr);
}

// NON_MATCHING: the return-value register and the SafeString temporary are allocated/scheduled
// differently (the two temporary stores are merged), so the function is a few bytes shorter.
bool PosTrackerUploader::initNexThread() {
    const nn::Result nifmResult = nn::nifm::Initialize();
    const nn::Result socketResult = nn::socket::Initialize(mNexMemory, 0x600000, 0x20000, 0xe);
    const s32 curlResult =
        curl_global_init_mem(3, curlMalloc, curlFree, curlRealloc, curlStrdup, curlCalloc);

    if (!nifmResult.IsSuccess() || !socketResult.IsSuccess() || curlResult != 0) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
        return false;
    }

    nn::nex::GlobalVariables::s_Allocate = nexMalloc;
    nn::nex::GlobalVariables::s_Free = nexFree;
    nn::nex::GlobalVariables::AcquireInstance();
    nn::nex::GlobalVariables::s_IsInitialized = 1;

    {
        const auto lock = sead::makeScopedLock(mNexCS);

        void* mem = nn::nex::RootObject::operator new(sizeof(nn::nex::NgsFacade));
        if (mem)
            ::new (mem) nn::nex::NgsFacade();
        mNgsFacade = static_cast<nn::nex::NgsFacade*>(mem);

        mem = nn::nex::RootObject::operator new(sizeof(nn::nex::ProtocolCallContext));
        if (mem)
            ::new (mem) nn::nex::ProtocolCallContext(nullptr);
        mProtocolCallContext = static_cast<nn::nex::ProtocolCallContext*>(mem);

        mNexThread = new (mNexHeap, 8) NexThread("NexThread", mNexHeap);
        mNexThread->start();
    }

    return true;
}

bool PosTrackerUploader::doUpload2(const nn::account::NetworkServiceAccountId& id,
                                   const char* token) {
    mProtocolCallContext->Reset();

    if (token[0] == sead::SafeString::cNullChar)
        return false;

    const nn::nex::qResult result = mNgsFacade->Login(
        mProtocolCallContext, 0x216d2800, nn::nex::g_LoginServiceName, id, token, 10000);
    if (!result.IsSuccess())
        return false;

    while (mProtocolCallContext->mState == 1)
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));

    if (!mProtocolCallContext->mResult.IsSuccess()) {
        mNgsFacade->GetLastLoginNnResult();
        return false;
    }

    return true;
}

// NON_MATCHING: the lookup and iteration code of the std::map-based qMap stand-in is scheduled
// differently and its empty test reads the size instead of the tree root, leaving the frame 16
// bytes smaller; the node allocation and insertion calls match the original.
bool PosTrackerUploader::doUpload3() {
    nn::nex::qMap<unsigned short, int> settings;
    nn::nex::qMap<unsigned short, int> intervals;
    nn::nex::UtilityClient utilityClient;

    if (!utilityClient.Bind(mNgsFacade->getCredentials()))
        return false;

    mProtocolCallContext->Reset();
    if (!utilityClient.GetIntegerSettings(mProtocolCallContext, 1, &settings))
        return false;

    while (mProtocolCallContext->mState == 1)
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));
    if (mProtocolCallContext->GetResult().IsError())
        return false;

    mProtocolCallContext->Reset();
    if (!utilityClient.GetIntegerSettings(mProtocolCallContext, 2, &intervals))
        return false;

    while (mProtocolCallContext->mState == 1)
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));
    if (mProtocolCallContext->GetResult().IsError())
        return false;

    utilityClient.Unbind();

    if (mUploadIntervalHours < 0) {
        mUploadEnabled = 1;
    } else {
        mUploadEnabled = 0;
        for (const auto& entry : intervals) {
            if (entry.second == mUploadIntervalHours) {
                mUploadEnabled = 1;
                break;
            }
        }
    }

    mIsPosTrackUploadAvailable = false;
    mIsSaveDataUploadAvailable = false;
    mPosTrackUploadIntervalHours = -1;
    mSaveDataUploadIntervalHours = -1;
    mUploadOption = 0;

    if (settings.empty())
        return true;

    mIsPosTrackUploadAvailable = settings[0] == 1;
    mPosTrackUploadIntervalHours = settings[2];
    mUploadOption = settings[3];
    mIsSaveDataUploadAvailable = settings[4] == 1;
    mSaveDataUploadIntervalHours = settings[5];

    return true;
}

bool PosTrackerUploader::doUpload4() {
    using DataStoreClient = nn::nex::DataStoreClientTemplate<nn::nex::DataStoreLogicServerClient>;

    void* mem = nn::nex::RootObject::operator new(sizeof(DataStoreClient));
    if (mem)
        ::new (mem) DataStoreClient();
    mDataStoreClient = static_cast<DataStoreClient*>(mem);

    // The scheduler lock guards the transfer buffer settings of the client.
    {
        DataStoreClient* client = mDataStoreClient;
        nn::nex::CriticalSection& cs = nn::nex::Scheduler::getInstance()->getCriticalSection();
        cs.Enter();
        client->mNumBuffers = 0x10;
        cs.Leave();
    }

    {
        DataStoreClient* client = mDataStoreClient;
        nn::nex::CriticalSection& cs = nn::nex::Scheduler::getInstance()->getCriticalSection();
        cs.Enter();
        client->mDownloadBufferSize = 0x8000;
        cs.Leave();
    }

    {
        DataStoreClient* client = mDataStoreClient;
        nn::nex::CriticalSection& cs = nn::nex::Scheduler::getInstance()->getCriticalSection();
        cs.Enter();
        client->mUploadBufferSize = 0x8000;
        cs.Leave();
    }

    {
        DataStoreClient* client = mDataStoreClient;
        nn::nex::CriticalSection& cs = nn::nex::Scheduler::getInstance()->getCriticalSection();
        cs.Enter();
        client->mSendBufferSize = 0x40000;
        cs.Leave();
    }

    {
        DataStoreClient* client = mDataStoreClient;
        nn::nex::CriticalSection& cs = nn::nex::Scheduler::getInstance()->getCriticalSection();
        cs.Enter();
        client->mReceiveBufferSize = 0x40000;
        cs.Leave();
    }

    return mDataStoreClient->Bind(mNgsFacade->getCredentials());
}

// NON_MATCHING: the parameter's member construction is scheduled differently, the byte-order
// conversion is an inline byte swap instead of a call through the library's conversion table
// (whose selected entry is the byte swap on this build), and PostObject uses the modelled vtable
// slot of the SDK client.
bool PosTrackerUploader::postTrackBlock(void* payload, s32 a2, u64 a3, s32 a4, bool a5) {
    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            return false;
        if (mStatus == 1)
            return false;
    }

    nn::nex::DataStorePreparePostParam param;
    param.mDataType = a2;

    nn::nex::String dataId;
    dataId.Format("%016llx", a3);
    param.mDataId = dataId;
    param.mContentType = a5 ? 0x15 : 0x14;

    const u32 data = __builtin_bswap32(static_cast<u32>(a4));
    param.mMetaBinary.clear();
    param.mMetaBinary.push_back(reinterpret_cast<const u8*>(&data), sizeof(data));

    if (mUploadOption != 0)
        param.mOption = mUploadOption;

    mProtocolCallContext->Reset();
    if (!mDataStoreClient->PostObject(mProtocolCallContext, param, &mPostedDataId, payload,
                                      false)) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
        return false;
    }

    mCallback = &PosTrackerUploader::onPostObjectDone;
    return true;
}

// NON_MATCHING: the parameter's member construction is scheduled differently and PostObject uses
// the modelled vtable slot of the SDK client.
bool PosTrackerUploader::postSaveData(void* payload, s32 a2, u64 a3, bool a4) {
    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            return false;
        if (mStatus == 1)
            return false;
    }

    nn::nex::DataStorePreparePostParam param;
    param.mDataType = a2;

    nn::nex::String dataId;
    dataId.Format("%016llx", a3);
    param.mDataId = dataId;
    param.mContentType = a4 ? 0x1a : 0x19;

    nn::nex::_DDL_DataStorePersistenceInitParam persistence;
    persistence.mDeleteLastObjectInterval = a4 ? 2 : 1;
    persistence.mDeleteLastObject = true;
    param.mPersistenceInitParam = persistence;

    mProtocolCallContext->Reset();
    if (!mDataStoreClient->PostObject(mProtocolCallContext, param, &mPostedDataId, payload,
                                      false)) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
        return false;
    }

    mCallback = &PosTrackerUploader::onPostObjectDone;
    return true;
}

// NON_MATCHING: the stored qResult copy is given its own stack slot, leaving the frame larger.
bool PosTrackerUploader::cleanUpNex() {
    if (mDataStoreClient) {
        if (mDataStoreClient->mCredentials)
            mDataStoreClient->Unbind();
        delete mDataStoreClient;
        mDataStoreClient = nullptr;
    }

    if (!mNgsFacade)
        return true;

    mProtocolCallContext->Reset();

    const nn::nex::qResult result = mNgsFacade->Logout(mProtocolCallContext);
    if (!result.IsSuccess())
        return false;

    while (mProtocolCallContext->mState == 1)
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));

    nn::nex::qResult ctxResult;
    ctxResult = mProtocolCallContext->GetResult();
    return ctxResult.IsSuccess();
}

void PosTrackerUploader::onPostObjectDone() {
    const s32 state = mProtocolCallContext->mState;
    if (state == 1)
        return;

    if (state == 2) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 3;
        mCallback = nullptr;
    } else {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }
}

// NON_MATCHING: the early returns are laid out as a separate epilogue before the body instead of
// branching to the single one at the end, which also swaps the temporaries' registers.
bool PosTrackerUploader::acquireNexUniqueId() {
    {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        if (mCallback)
            return false;
        if (mStatus == 1)
            return false;
    }

    nn::nex::UtilityClient utilityClient;
    bool result = utilityClient.Bind(mNgsFacade->getCredentials());
    if (result) {
        mProtocolCallContext->Reset();
        result = utilityClient.AcquireNexUniqueId(mProtocolCallContext, &mNexUniqueId);
        if (result)
            mCallback = &PosTrackerUploader::onAcquireNexUniqueIdDone;
    }

    if (!result) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }

    return result;
}

void PosTrackerUploader::onAcquireNexUniqueIdDone() {
    const s32 state = mProtocolCallContext->mState;
    if (state == 1)
        return;

    if (state == 2) {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 3;
        mCallback = nullptr;
    } else {
        const auto lock = sead::makeScopedLock(mCallbackCS);
        mStatus = 2;
        mCallback = nullptr;
    }
}

}  // namespace uking
