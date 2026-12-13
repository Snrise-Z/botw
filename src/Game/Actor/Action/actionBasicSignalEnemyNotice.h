#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BasicSignalEnemyNotice : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BasicSignalEnemyNotice, ksys::act::ai::Action)
public:
    explicit BasicSignalEnemyNotice(const InitArg& arg);
    ~BasicSignalEnemyNotice() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Called when the actor starts emitting the basic signal.
    virtual void onBasicSigOn() {}
    /// Called when the actor stops emitting the basic signal.
    virtual void onBasicSigOff() {}
    virtual void calcBasicSigOn() {}
    virtual void calcBasicSigOff() {}

    // 0x1c
    bool mBasicSigOn = false;
};

}  // namespace uking::action
