#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqTwoLineReachableTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqTwoLineReachableTarget, ksys::act::ai::Ai)
public:
    explicit SeqTwoLineReachableTarget(const InitArg& arg);
    ~SeqTwoLineReachableTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual void changeToFirstAction(ksys::act::ai::InlineParamPack* params = nullptr);
    virtual void changeToSecondAction();
    virtual const sead::Vector3f* getTargetPos() = 0;

protected:
    // static_param at offset 0x38
    const int* mReachableCheckType1_s{};
    // static_param at offset 0x40
    const int* mReachableCheckType2_s{};
};
KSYS_CHECK_SIZE_NX150(SeqTwoLineReachableTarget, 0x48);

}  // namespace uking::ai
