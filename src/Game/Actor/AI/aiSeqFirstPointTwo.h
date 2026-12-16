#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqFirstPointTwo : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqFirstPointTwo, ksys::act::ai::Ai)
public:
    explicit SeqFirstPointTwo(const InitArg& arg);
    ~SeqFirstPointTwo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const bool* mIsFinishedByFailAction_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};
    // 0x48, copied from mTargetPos_d on enter
    sead::Vector3f mTargetPos{};
};
KSYS_CHECK_SIZE_NX150(SeqFirstPointTwo, 0x58);

}  // namespace uking::ai
