#pragma once

#include "Game/Actor/AI/aiInsectRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InsectFairyRoot : public InsectRoot {
    SEAD_RTTI_OVERRIDE(InsectFairyRoot, InsectRoot)
public:
    explicit InsectFairyRoot(const InitArg& arg);
    ~InsectFairyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool shouldFlee() override;
    void changeToThawed() override;
    /// Switches to the child action played right after the actor thaws out.
    virtual void changeToAfterThaw();

protected:
};

}  // namespace uking::ai
