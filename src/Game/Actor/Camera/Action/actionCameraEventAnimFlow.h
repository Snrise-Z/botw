#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnimFlow : public CameraEventAnimFlowBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnimFlow, CameraEventAnimFlowBase)
public:
    explicit CameraEventAnimFlow(const InitArg& arg);
    ~CameraEventAnimFlow() override;

protected:
    u8 getTargetActor() const override;
    void initTargetActor() override;
    const sead::SafeString& getActorName() const override;
    const sead::SafeString& getUniqueName() const override;
    u8 getTargetActorPosReferenceMode() const override;
    void initTargetActorPosReferenceMode() override;
    u8 getTargetActorDirReferenceMode() const override;
    void initTargetActorDirReferenceMode() override;
    bool isAccept1FrameDelay() const override;
    void loadEventParamsImpl_() override;

    // dynamic2_param at offset 0x180
    s32* mTargetActor_d{};
    // dynamic2_param at offset 0x188
    s32* mTargetActorPosReferenceMode_d{};
    // dynamic2_param at offset 0x190
    s32* mTargetActorDirReferenceMode_d{};
    // dynamic2_param at offset 0x198
    bool* mAccept1FrameDelay_d{};
    // dynamic_param at offset 0x1a0
    sead::SafeString mActorName{};
    // dynamic_param at offset 0x1b0
    sead::SafeString mUniqueName{};
    // 0x1c0
    u8 mTargetActor{4};
    // 0x1c1
    u8 mTargetActorPosReferenceMode{4};
    // 0x1c2
    u8 mTargetActorDirReferenceMode{4};
};

KSYS_CHECK_SIZE_NX150(CameraEventAnimFlow, 0x1c8);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that derive from it, like in the original. The translation unit that owns the vtable
// expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef CAMERA_EVENT_ANIM_FLOW_EMIT_OUT_OF_LINE_DTOR
inline CameraEventAnimFlow::~CameraEventAnimFlow() = default;
#endif

}  // namespace uking::action
