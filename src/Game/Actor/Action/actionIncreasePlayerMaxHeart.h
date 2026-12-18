#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class IncreasePlayerMaxHeart : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(IncreasePlayerMaxHeart, ksys::act::ai::Action)
public:
    explicit IncreasePlayerMaxHeart(const InitArg& arg);
    ~IncreasePlayerMaxHeart() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    enum class State {
        ShowGauge = 0,
        PlayDemo = 1,
        WaitForDemo = 2,
        Done = 3,
    };

    // dynamic_param at offset 0x20
    int* mValue_d{};
    // dynamic_param at offset 0x28
    bool* mIsMoveCenter_d{};
    // 0x30
    State mState = State::ShowGauge;
};
KSYS_CHECK_SIZE_NX150(IncreasePlayerMaxHeart, 0x38);

}  // namespace uking::action
