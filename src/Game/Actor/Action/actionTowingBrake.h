#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TowingBrake : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TowingBrake, ksys::act::ai::Action)
public:
    explicit TowingBrake(const InitArg& arg);
    ~TowingBrake() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(TowingBrake, 0x20);

}  // namespace uking::action
