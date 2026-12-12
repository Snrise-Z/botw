#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/actSineEaseTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventAnimBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventAnimBase, CameraEvent)
public:
    explicit CameraEventAnimBase(const InitArg& arg);
    ~CameraEventAnimBase() override = default;

protected:
    virtual void resetElapsedTime();
    virtual void updateElapsedTime();
    virtual f32 getElapsedTime() const;
    virtual void getSceneName(sead::BufferedSafeString* name) const;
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
    virtual void loadEventParamsImpl_() override;

    // 0x50
    ksys::act::BaseProcLink mBaseProcLink;
    // 0x60
    sead::Matrix34f mTargetActorMtx;
    // 0x90
    s32 mState;
    // 0x94
    u8 _94[0xc];
    // 0xa0
    void* _a0;
    // 0xa8
    void* _a8;
    // 0xb0
    void* _b0;
    // 0xb8
    s32 _b8;
    // 0xbc
    u8 _bc[0x4];
    // 0xc0
    uking::act::SineEaseTimer mTimer;
    // 0xe0
    sead::SafeString mSceneName;
    // 0xf0
    sead::SafeString mCameraName;
    // 0x100
    u8 _100[0x7b];
};

}  // namespace uking::action
