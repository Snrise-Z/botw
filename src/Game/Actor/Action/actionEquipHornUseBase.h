#pragma once

#include "Game/Actor/Action/actionTimeredASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipHornUseBase : public TimeredASPlay {
    SEAD_RTTI_OVERRIDE(EquipHornUseBase, TimeredASPlay)
public:
    explicit EquipHornUseBase(const InitArg& arg);
    ~EquipHornUseBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void onPreDelete() override;
    bool hasPreDeleteCb() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const int* mWeaponIdx_s{};
    // static_param at offset 0x68
    const int* mSignalOnTime_s{};
    // Not a static_param: time left until the signal is emitted.
    /* 0x70 */ f32 mSignalTimer{};
    /// Whether the basic signal has already been emitted.
    /* 0x74 */ bool mIsSignalOn{};
};

}  // namespace uking::action
