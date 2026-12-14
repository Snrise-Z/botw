#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
class Pane;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace uking::ui {

class PictureResource;

/// Asynchronous picture loader (used by the album, the pause menu, etc.).
class PictureLoader {
public:
    /// Describes a picture load request: which file to load and how to decode it.
    struct LoadArg : public ksys::TaskData {
        SEAD_RTTI_OVERRIDE(LoadArg, ksys::TaskData)

        LoadArg();
        virtual ~LoadArg();

        sead::FixedSafeString<64> mPath;  // 0x08
        sead::FixedSafeString<64> mName;  // 0x60
        sead::SafeString mSuffix;         // 0xb8
        s32 mDecodeParam = 8;             // 0xc8
        u8 mTextureSlot = 0;              // 0xcc
        u8 mSlotAssigned = 0;             // 0xcd
        u32 mRetryLimit = 100;            // 0xd0
    };
    KSYS_CHECK_SIZE_NX150(LoadArg, 0xd8);

    /// An entry in the loader's fixed-size request pool.
    struct Request {
        union {
            Request* mNext;
            u32 mType;
        };
    };
    KSYS_CHECK_SIZE_NX150(Request, 8);

    /// The load state.
    ///
    /// Idle/Released wait for a queued request; the loading states walk through loading, parsing
    /// and decoding the JPEG; the release states tear the textures down again.
    enum class State : s32 {
        Idle = 0,
        Loading = 1,
        Parsing = 2,
        Decoding = 3,
        Decoded = 4,
        Loaded = 5,
        ReleaseWaitStart = 6,
        ReleaseWait = 7,
        ReleaseStart = 8,
        Releasing = 9,
        Unloading = 10,
        UnloadWaiting = 11,
        ReleaseFinishing = 12,
        Released = 13,
    };

    /// Holds the loader's request queue, its request pool and the current/pending load arguments.
    struct TaskData : public ksys::TaskData {
        TaskData();
        virtual ~TaskData();

        sead::PtrArray<Request> mQueue;                  // 0x08
        Request* mFreeList = nullptr;                    // 0x18
        Request* _20 = nullptr;                          // 0x20
        Request mRequests[2]{};                          // 0x28
        Request* mQueueBuffer[2]{};                      // 0x38
        State mState = State::Released;                  // 0x48
        LoadArg mRequestArg;                             // 0x50
        LoadArg mActiveArg;                              // 0x128
        ksys::ManagedTaskHandle* mTaskHandle = nullptr;  // 0x200
    };
    KSYS_CHECK_SIZE_NX150(TaskData, 0x208);

    PictureLoader();
    ~PictureLoader();

    void initPane(sead::Heap* heap, eui::LayoutEx* layout, const sead::SafeString& name);
    void initAnimator(eui::LayoutEx* layout, const sead::SafeString& name);
    void update();
    bool isLoaded() const;
    bool isReleased() const;
    nn::ui2d::TextureInfo* getLoadedResourceData();
    void requestLoad(const LoadArg& arg);

    void requestUnload();
    void release();

private:
    bool stepLoadState(void*);
    void processRequestQueue(ksys::TaskPostRunResult* result, const ksys::TaskPostRunContext& ctx);
    void onTaskRemoved(const ksys::TaskRemoveCallbackContext& ctx);

    s32 mTimestamp = 0;                                          // 0x00
    u32 mRetryCount;                                             // 0x04
    bool mApplied = false;                                       // 0x08
    ksys::res::Handle* mHandle = nullptr;                        // 0x10
    nn::ui2d::Material* mMaterial = nullptr;                     // 0x18
    nn::ui2d::TextureInfo mTextureInfo;                          // 0x20
    eui::Animator* mAnimator = nullptr;                          // 0x38
    sead::CriticalSection mCriticalSection;                      // 0x40
    TaskData mData;                                              // 0x80
    ksys::TaskDelegateT<PictureLoader> mTaskDelegate;            // 0x288
    ksys::TaskPostRunCallbackT<PictureLoader> mPostRunCallback;  // 0x2a8
    ksys::TaskRemoveCallbackT<PictureLoader> mRemoveCallback;    // 0x2c8
};
KSYS_CHECK_SIZE_NX150(PictureLoader, 0x2e8);

}  // namespace uking::ui
