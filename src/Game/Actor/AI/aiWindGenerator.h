#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WindGenerator : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WindGenerator, ksys::act::ai::Ai)
public:
    explicit WindGenerator(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    /// Changes to the child that waits for the wind to be turned on.
    virtual void changeToWait();
    /// Changes to the child that controls the wind.
    virtual void changeToWindControl();
};

}  // namespace uking::ai
