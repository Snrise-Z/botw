#pragma once

#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraAI : public ksys::act::ai::Ai, public uking::act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraAI, ksys::act::ai::Ai)
public:
    explicit CameraAI(const InitArg& arg);
    ~CameraAI() override = default;

protected:
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual bool initImpl_(sead::Heap* heap);
    virtual void enterImpl_(ksys::act::ai::InlineParamPack* params);
    virtual void calcImpl_();
    virtual void leaveImpl_();
    virtual void loadParamsImpl_();
};

}  // namespace uking::ai
