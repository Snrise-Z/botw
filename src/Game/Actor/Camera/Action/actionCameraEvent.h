#pragma once

#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEvent : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraEvent, CameraAction)
public:
    explicit CameraEvent(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;
    s32 getSoundListenerMode() const override;
    void updateFramesSinceEvent() override;

    virtual bool initEventImpl_(sead::Heap* heap);
    virtual void enterEventImpl_();
    virtual void calcEventImpl_();
    virtual void leaveEventImpl_();
    virtual void loadEventParamsImpl_();
};

}  // namespace uking::action
