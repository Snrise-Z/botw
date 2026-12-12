#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventAnimBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventAnimBase, CameraEvent)
public:
    explicit CameraEventAnimBase(const InitArg& arg);
    ~CameraEventAnimBase() override = default;

protected:
    // The virtual functions below are declared here so that CameraEventAnim can override the
    // ones it needs; several of them are shared with CameraEvent and CameraAction.
    virtual void initImpl_();
    virtual void enterImpl_(ksys::act::ai::InlineParamPack* params);
    virtual void calcImpl_();
    virtual void leaveImpl_();
    virtual void loadParamsImpl_();
    virtual bool isTalkCamera() const;
    virtual u8 getSoundListenerMode() const;
    virtual bool shouldSetCameraFlag4000() const;
    virtual void updateCameraUpVector();
    virtual void updateFramesSinceEvent();
    virtual void initEventImpl_();
    virtual void enterEventImpl_();
    virtual void calcEventImpl_();
    virtual void leaveEventImpl_();
    virtual void loadEventParamsImpl_();
    virtual void resetElapsedTime();
    virtual void updateElapsedTime();
    virtual f32 getElapsedTime() const;
    virtual sead::SafeString& getSceneName() const;
    virtual bool isAbsolute() const;
    virtual u8 getTargetActor() const;
    virtual void initTargetActor();
    virtual const sead::SafeString& getActorName() const;
    virtual const sead::SafeString& getUniqueName() const;
    virtual u8 getTargetActorPosReferenceMode() const;
    virtual void initTargetActorPosReferenceMode();
    virtual u8 getTargetActorDirReferenceMode() const;
    virtual void initTargetActorDirReferenceMode();
    virtual bool isAccept1FrameDelay() const;

    ksys::act::BaseProcLink mTargetActorLink;  // 0x50
    sead::Matrix34f mTargetActorMtx;           // 0x60
    s32 mState;                                // 0x90
    u8 _94[0xc];                               // 0x94
    void* _a0;                                 // 0xa0
    void* _a8;                                 // 0xa8
    void* _b0;                                 // 0xb0
    s32 _b8;                                   // 0xb8
    u8 _bc[0x4];                               // 0xbc
    u8 _c0[0x20];                              // 0xc0 (uking::act::SineEaseTimer)
    sead::SafeString mSceneName;               // 0xe0
    sead::SafeString mCameraName;              // 0xf0
    f32* mStartFrame;                          // 0x100
    f32* mEndFrame;                            // 0x108
    f32* mDOFStartFrame;                       // 0x110
    f32* mFocalLength;                         // 0x118
    f32* mAperture;                            // 0x120
    f32* mDOFBlurStart;                        // 0x128
    f32* mDOFEndFrame;                         // 0x130
    f32* mFocalLengthEnd;                      // 0x138
    f32* mApertureEnd;                         // 0x140
    f32* mDOFBlurEnd;                          // 0x148
    f32* mOverwriteAtDist;                     // 0x150
    f32* mInterpolateCount;                    // 0x158
    bool* mDOFUse;                             // 0x160
    bool* mOverwriteAt;                        // 0x168
    bool* mBgCheck;                            // 0x170
    u8 _178[0x8];                              // 0x178
};

}  // namespace uking::action
