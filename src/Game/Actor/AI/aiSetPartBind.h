#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SetPartBind : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SetPartBind, ksys::act::ai::Ai)
public:
    explicit SetPartBind(const InitArg& arg);
    ~SetPartBind() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Binds the partial animation bones named by BaseNodeName and PartialNodeName on the two
    /// animation sequence sets used by this action.
    void setupPartialAnmBones();

    // static_param at offset 0x38
    sead::SafeString mBaseNodeName_s{};
    // static_param at offset 0x48
    sead::SafeString mPartialNodeName_s{};
};
KSYS_CHECK_SIZE_NX150(SetPartBind, 0x58);

}  // namespace uking::ai
