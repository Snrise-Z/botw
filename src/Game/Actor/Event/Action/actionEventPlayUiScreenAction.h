#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::ui {
class ScreenBaseEx;
}

namespace uking::action {

class EventPlayUiScreenAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventPlayUiScreenAction, ksys::act::ai::Action)
public:
    explicit EventPlayUiScreenAction(const InitArg& arg);
    ~EventPlayUiScreenAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mClipIndex_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mScreenName_d{};

private:
    // The ID is looked up again before updating or closing the borrowed screen.
    s32 mScreenId = 99;
    ksys::ui::ScreenBaseEx* mScreen = nullptr;
};
KSYS_CHECK_SIZE_NX150(EventPlayUiScreenAction, 0x48);

}  // namespace uking::action
