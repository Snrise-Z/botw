#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <nn/account.h>
#include <nn/nex.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::nex {
class DataStoreLogicServerClient;
}

namespace uking {

/// Uploads the player's position history and save data to the NEX servers.
/// The actual NEX work runs on a background thread; this class only manages the
/// request/response state machine.
class PosTrackerUploader {
    SEAD_SINGLETON_DISPOSER(PosTrackerUploader)

public:
    /// Background thread that keeps track of whether the network is available.
    class NexThread : public sead::Thread {
    public:
        NexThread(const sead::SafeString& name, sead::Heap* heap)
            : sead::Thread(name, heap, 0x10, sead::MessageQueue::BlockType::NonBlocking, 0x7fffffff,
                           0x2000, 0x20),
              mSleepSpan(sead::TickSpan::makeFromMilliSeconds(500)) {}
        ~NexThread() override;

    protected:
        void calc_(sead::MessageQueue::Element msg) override;
        friend class PosTrackerUploader;

    private:
        sead::TickSpan mSleepSpan;         // 0x100
        bool mIsNetworkAvailable = false;  // 0x108
        sead::CriticalSection mCS;         // 0x110
    };
    KSYS_CHECK_SIZE_NX150(NexThread, 0x150);

    ~PosTrackerUploader();
    PosTrackerUploader() = default;

    bool initHeaps(sead::Heap* heap, s32 interval_hours);
    void calc();

    static void* curlMalloc(size_t size);
    static void curlFree(void* ptr);
    static void* curlRealloc(void* ptr, size_t size);
    static char* curlStrdup(const char* str);
    static void* curlCalloc(size_t count, size_t size);

    static void* nexMalloc(size_t size);
    static void nexFree(void* ptr);

    s32 getStatus();
    bool queueUpload();
    bool doUpload(void*);
    bool queueCleanUp();
    bool doCleanUp(void*);

    bool initNexThread();
    bool doUpload1();
    bool doUpload2(const nn::account::NetworkServiceAccountId& id, const char* token);
    bool doUpload3();
    bool doUpload4();
    bool cleanUpNex();
    bool finalizeNex();
    bool postTrackBlock(void* payload, s32 data_type, u64 nex_unique_id, s32 block_index,
                        bool is_hard);
    bool postSaveData(void* payload, s32 data_type, u64 nex_unique_id, bool is_hard_mode);
    void onPostObjectDone();
    bool acquireNexUniqueId();
    void onAcquireNexUniqueIdDone();

private:
    sead::Heap* mNexHeap = nullptr;   // 0x20
    u8* mNexMemory = nullptr;         // 0x28
    sead::Heap* mCurlHeap = nullptr;  // 0x30
    NexThread* mNexThread = nullptr;  // 0x38

    ksys::TaskDelegateT<PosTrackerUploader> mTaskDelegate;  // 0x40

    sead::CriticalSection mNexCS;       // 0x60
    sead::CriticalSection mCallbackCS;  // 0xa0

    void (PosTrackerUploader::*mCallback)() = nullptr;  // 0xe0

    s32 mStatus = 0;                 // 0xf0
    u8 mIsNetworkAvailable = false;  // 0xf4
    bool mUploadDone = false;        // 0xf5
    u8 mUploadEnabled = 1;           // 0xf6

    nn::nex::NgsFacade* mNgsFacade = nullptr;                      // 0xf8
    nn::nex::ProtocolCallContext* mProtocolCallContext = nullptr;  // 0x100
    nn::nex::DataStoreClientTemplate<nn::nex::DataStoreLogicServerClient>* mDataStoreClient =
        nullptr;                            // 0x108
    u8 mIsPosTrackUploadAvailable = false;  // 0x110
    u8 mIsSaveDataUploadAvailable = false;  // 0x111
    s16 mPosTrackUploadIntervalHours = -1;  // 0x112
    s16 mSaveDataUploadIntervalHours = -1;  // 0x114
    u16 mUploadOption = 0;                  // 0x116

    s32 mUploadIntervalHours = -1;  // 0x118

    u64 mPostedDataId = 0;  // 0x120
    u64 mNexUniqueId = 0;   // 0x128
};
KSYS_CHECK_SIZE_NX150(PosTrackerUploader, 0x130);

/// Loads the network service account ID and its token. Implemented elsewhere.
bool loadNetworkServiceAccountIdToken(char* buffer, nn::account::NetworkServiceAccountId* id,
                                      char* token);

}  // namespace uking
