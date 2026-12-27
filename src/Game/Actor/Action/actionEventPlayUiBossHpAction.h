#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::ui {
class ScreenBaseEx;
}

namespace uking::action {

class EventPlayUiBossHpAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventPlayUiBossHpAction, ksys::act::ai::Action)
public:
    explicit EventPlayUiBossHpAction(const InitArg& arg);
    ~EventPlayUiBossHpAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mClipIndex_d{};

private:
    ksys::ui::ScreenBaseEx* mScreen = nullptr;
    // Uses the event actor's ID when available, otherwise a random ID.
    u32 mGaugeId = 0;
    s32 mLastGaugeRateCopyFrame = -1;
};
KSYS_CHECK_SIZE_NX150(EventPlayUiBossHpAction, 0x38);

}  // namespace uking::action
