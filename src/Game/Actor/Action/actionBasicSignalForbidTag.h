#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BasicSignalForbidTag : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BasicSignalForbidTag, ksys::act::ai::Action)
public:
    explicit BasicSignalForbidTag(const InitArg& arg);
    ~BasicSignalForbidTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Adds the tag to the actor's forbidden tags while the basic signal is on.
    virtual void applyForbid() {}
    /// Removes the tag from the actor's forbidden tags while the basic signal is off.
    virtual void releaseForbid() {}
};

}  // namespace uking::action
