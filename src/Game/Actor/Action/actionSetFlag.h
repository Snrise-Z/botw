#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetFlag : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SetFlag, ksys::act::ai::Action)
public:
    explicit SetFlag(const InitArg& arg);
    ~SetFlag() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
    virtual sead::SafeString* getFlagName() = 0;
    virtual void makeGetFlagName() = 0;
};

}  // namespace uking::action
