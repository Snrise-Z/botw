#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/Actor/resResourceActorCapture.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class EntryFactoryBase;
}

namespace ksys::act {

class Actor;

// TODO: incomplete
class ActorCaptureMgr {
public:
    struct InitArg {
        sead::Heap* heap;
    };

    ActorCaptureMgr();
    virtual ~ActorCaptureMgr();

    void init(const InitArg& arg);
    void setCamera(Actor* camera);

    void loadCaptureParam();
    const char* getCapturedActorName() const;

private:
    Actor* mActor{};
    Actor* mCamera{};
    res::EntryFactoryBase* mFactory{};
    res::Handle mDummyFile;
    res::Handle mCaptureParamFile;
    sead::FixedSafeString<64> mStr;
    sead::FixedSafeString<256> mStr2;
    res::ActorCapture mRes;
    /// Flags driving the actor capture (Hyrule Compendium picture) request.
    struct CaptureFlags {
        CaptureFlags() {
            _768 = 0;
            mIsScreenshotRequested = false;
            mIsCaptureTimerActive = false;
            mHasCaptureFinished = false;
            mIsCapturing = false;
        }
        u8 _768;  // unused
        /// Set to take a picture of the current capture actor.
        bool mIsScreenshotRequested;  // 0x769
        /// Set while the 30 second capture timer is running.
        bool mIsCaptureTimerActive;  // 0x76a
        /// Set once the capture has finished; checked and cleared by the timeout handler.
        bool mHasCaptureFinished;  // 0x76b
        /// Set while a capture is in progress.
        bool mIsCapturing;  // 0x76c
    } mCaptureFlags;
    /// Armor dye colour the capture actor is spawned with ("ArmorDyeColor").
    s32 mArmorDyeColor = -1;
    /// Index into the capture type name table; clamped to [0, 11).
    u32 mCaptureType{};
    /// Number appended to the capture file name ("%03d").
    u32 mCaptureNumber{};
    Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(ActorCaptureMgr, 0x788);

}  // namespace ksys::act
