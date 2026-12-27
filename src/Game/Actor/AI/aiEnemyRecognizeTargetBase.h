#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyRecognizeTargetBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyRecognizeTargetBase, ksys::act::ai::Ai)
public:
    explicit EnemyRecognizeTargetBase(const InitArg& arg);
    ~EnemyRecognizeTargetBase() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;
    void calc_() override;
    virtual bool shouldSummon() const;
    virtual bool summon();

    bool shouldBlowHorn() const;

    friend void changeToContactState(EnemyRecognizeTargetBase* ai);
    friend void changeToDiscoverState(EnemyRecognizeTargetBase* ai);

    // static_param at offset 0x38
    const int* mLostTimer_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const int* mCryInterval_s{};
    // static_param at offset 0x50
    const int* mRandomCryInterval_s{};
    // static_param at offset 0x58
    const int* mRandomCryIntervalMax_s{};
    // static_param at offset 0x60
    const float* mSpreadDist_s{};
    // static_param at offset 0x68
    const float* mNoCryDist_s{};

    // Members in [0x70, 0x78) are not modelled yet.
    u8 _70[0x8];  // 0x70
                  /// Countdown until the enemy next cries for contact.
    /* 0x78 */ f32 mCryTimer{};
    /// Randomised interval until the next cry for contact.
    /* 0x7c */ f32 mCryInterval{};
    // Members up to the derived class's map unit params are not modelled yet.
    u8 _80[0x128 - 0x80];  // 0x80
};

}  // namespace uking::ai
