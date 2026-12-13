#pragma once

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
    u8 _60[0x11c];
};

}  // namespace uking::action
