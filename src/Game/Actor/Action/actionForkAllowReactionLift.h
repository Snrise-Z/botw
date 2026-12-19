#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkAllowReactionLift : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkAllowReactionLift, ksys::act::ai::Action)
public:
    explicit ForkAllowReactionLift(const InitArg& arg);
    ~ForkAllowReactionLift() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x20
    bool* mIsAllowReactionLift_a{};
    // 0x28: whether the "Grab" attention client was already enabled on enter
    bool mWasGrabAttClientEnabled{};
};
KSYS_CHECK_SIZE_NX150(ForkAllowReactionLift, 0x30);

}  // namespace uking::action
