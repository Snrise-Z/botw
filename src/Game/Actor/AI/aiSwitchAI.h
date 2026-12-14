#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwitchAI, ksys::act::ai::Ai)
public:
    explicit SwitchAI(const InitArg& arg);
    ~SwitchAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns whether the switch's "signal" (basic signal) is currently on.
    virtual bool isSignalOn();
    virtual bool shouldTurnOn();
    virtual bool shouldTurnOff();
    virtual bool isTurnOnFinished();
    virtual bool isTurnOffFinished();
    virtual void onNoStateChange();

    virtual void changeToOffWait();
    virtual void changeToOnWait();
    virtual void changeToOff();
    virtual void changeToOn();
};

}  // namespace uking::ai
