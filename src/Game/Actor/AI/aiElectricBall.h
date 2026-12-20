#pragma once

#include "Game/Actor/AI/aiSimpleLiftable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ElectricBall : public SimpleLiftable {
    SEAD_RTTI_OVERRIDE(ElectricBall, SimpleLiftable)
public:
    explicit ElectricBall(const InitArg& arg);

    // NON_MATCHING: the original inlines MessageReceiverLifted's destructor here (through
    // SimpleLiftable's inline destructor); that destructor is defined out of line, so this one
    // calls it instead. Codegen only.
    ~ElectricBall() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0xc8
    const float* mTargetVol_s{};
};
KSYS_CHECK_SIZE_NX150(ElectricBall, 0xd0);

}  // namespace uking::ai
