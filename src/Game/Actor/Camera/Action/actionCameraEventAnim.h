#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnim : public CameraEventAnimBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnim, CameraEventAnimBase)
public:
    explicit CameraEventAnim(const InitArg& arg);
    ~CameraEventAnim() override;

protected:
    void loadEventParamsImpl_() override;
    f32 getElapsedTime() const override;
    u8 getTargetActor() const override;
    void initTargetActor() override;
    const sead::SafeString& getActorName() const override;
    const sead::SafeString& getUniqueName() const override;
    u8 getTargetActorPosReferenceMode() const override;
    void initTargetActorPosReferenceMode() override;
    u8 getTargetActorDirReferenceMode() const override;
    void initTargetActorDirReferenceMode() override;
    bool isAccept1FrameDelay() const override;

    s32* mClipIndex_d{};                    // 0x180
    s32* mTargetActor_d{};                  // 0x188
    s32* mTargetActorPosReferenceMode_d{};  // 0x190
    s32* mTargetActorDirReferenceMode_d{};  // 0x198
    bool* mAccept1FrameDelay_d{};           // 0x1a0
    sead::SafeString mActorName_d;          // 0x1a8
    sead::SafeString mUniqueName_d;         // 0x1b8
    u8 mTargetActorType = 4;                // 0x1c8
    u8 mTargetActorPosReferenceMode = 4;    // 0x1c9
    u8 mTargetActorDirReferenceMode = 4;    // 0x1ca
};

KSYS_CHECK_SIZE_NX150(CameraEventAnim, 0x1d0);

}  // namespace uking::action
