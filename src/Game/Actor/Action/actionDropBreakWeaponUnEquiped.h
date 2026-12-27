#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DropBreakWeaponUnEquiped : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DropBreakWeaponUnEquiped, ksys::act::ai::Action)
public:
    explicit DropBreakWeaponUnEquiped(const InitArg& arg);
    ~DropBreakWeaponUnEquiped() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mBoundNum_s{};
    // static_param at offset 0x28
    const int* mKillTimer_s{};

private:
    /* 0x30 */ f32 mRemainingKillTime{};
    /* 0x34 */ u32 mBouncesLeft{};
};
KSYS_CHECK_SIZE_NX150(DropBreakWeaponUnEquiped, 0x38);

}  // namespace uking::action
