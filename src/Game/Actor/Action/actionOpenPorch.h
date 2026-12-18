#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OpenPorch : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(OpenPorch, ksys::act::ai::Action)
public:
    explicit OpenPorch(const InitArg& arg);
    ~OpenPorch() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mRockCategory_d{};

    // 0x28: set once the pause menu screen has been confirmed open.
    bool mIsPauseMenuOpened = false;
    // 0x29: set once the porch menu has been requested to open.
    bool mIsOpenRequested = false;
};
KSYS_CHECK_SIZE_NX150(OpenPorch, 0x30);

}  // namespace uking::action
