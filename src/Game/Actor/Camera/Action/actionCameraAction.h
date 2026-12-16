#pragma once

#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAction : public ksys::act::ai::Action, public uking::act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraAction, ksys::act::ai::Action)
public:
    explicit CameraAction(const InitArg& arg);
    ~CameraAction() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool initImpl_(sead::Heap* heap);
    virtual void enterImpl_(ksys::act::ai::InlineParamPack* params);
    virtual void calcImpl_();
    virtual void leaveImpl_();
    virtual void loadParamsImpl_();
    virtual bool isTalkCamera() const;
    virtual s32 getSoundListenerMode() const;
    virtual bool shouldSetCameraFlag4000() const;
    virtual void updateCameraUpVector();
    virtual void updateFramesSinceEvent();

    // 0x30
    u64 _30{};
    // 0x38
    u32 _38{};
    // static_param at offset 0x40
    const bool* mBowFlag_s{};
    // 0x48
    u8 _48{};
};

}  // namespace uking::action
