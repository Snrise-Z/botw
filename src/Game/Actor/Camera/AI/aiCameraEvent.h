#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraEvent : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraEvent, CameraAI)
public:
    explicit CameraEvent(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    virtual bool initEventImpl_(sead::Heap* heap);
    virtual void enterEventImpl_(ksys::act::ai::InlineParamPack* params);
    virtual void calcEventImpl_();
    virtual void leaveEventImpl_();
    virtual void loadEventParamsImpl_();
};

}  // namespace uking::ai
