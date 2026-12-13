#pragma once

#include <basis/seadTypes.h>
#include <container/seadRingBuffer.h>
#include <framework/seadCalculateTask.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Utils/Types.h"

namespace uking::frm {

class ErrorViewerTask : public sead::CalculateTask {
    SEAD_RTTI_OVERRIDE(ErrorViewerTask, sead::CalculateTask)

public:
    ErrorViewerTask(const sead::TaskConstructArg& arg);
    ~ErrorViewerTask() override;

    /// A queued error that should be shown to the player.
    struct Entry {
        Entry();

        bool isValid() const;

        u32 mId;     // 0x00
        u32 mValue;  // 0x04
    };

    /// The state reported to the game by getState().
    struct State {
        s32 mState;    // 0x00
        s32 mResult;   // 0x04
        Entry mEntry;  // 0x08
    };

    static ErrorViewerTask* instance() { return sInstance; }
    static void setInstance(ErrorViewerTask* instance);

    void pushError(Entry entry);
    State getState();

    void enter() override;
    void exit() override;
    void calc() override;

    void pushBackDrawMethods();
    void registerNfpCallbacks();

private:
    static ErrorViewerTask* sInstance;

    /// Clears the singleton pointer when the instance is destroyed.
    struct InstancePtrClearer {
        ~InstancePtrClearer() {
            if (mClearOnDestruction)
                ErrorViewerTask::sInstance = nullptr;
        }

        bool mClearOnDestruction = false;
    };

    InstancePtrClearer mInstancePtrClearer;                      // 0x168
    sead::CriticalSection mCS;                                   // 0x170
    sead::FixedRingBuffer<Entry, 64> mErrorQueue;                // 0x1b0
    s32 mState;                                                  // 0x3c8
    Entry mCurrentError;                                         // 0x3cc
    u8 _3d4[0x4];                                                // 0x3d4
    u8* mBuffer;                                                 // 0x3d8
    s32 mIdleCounter;                                            // 0x3e0
    bool mPrevAutoDimEnabled;                                    // 0x3e4
    bool mOwnsBuffer;                                            // 0x3e5
    bool mWasErrorViewerOpen;                                    // 0x3e6
    bool mIsErrorViewerOpen;                                     // 0x3e8
    u8 _3e9[0x7];                                                // 0x3e9
    agl::lyr::DrawMethod mDrawMethod1;                           // 0x3f0
    agl::lyr::DrawMethod mDrawMethod2;                           // 0x450
    State mState2;                                               // 0x4b0
    sead::Delegate1<ErrorViewerTask, Entry> mPushErrorDelegate;  // 0x4c0
    sead::DelegateR<ErrorViewerTask, State> mGetStateDelegate;   // 0x4e0
    Entry mLastError;                                            // 0x500
};
KSYS_CHECK_SIZE_NX150(ErrorViewerTask, 0x508);

}  // namespace uking::frm
