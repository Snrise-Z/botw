#pragma once

#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FallAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FallAttack, ksys::act::ai::Action)
public:
    explicit FallAttack(const InitArg& arg);
    ~FallAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual s32 getAtAttr();
    virtual s32 getAtAttrNoWeapon();

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mGravity_s{};
    // static_param at offset 0x30
    const float* mJustAvoidDist_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // static_param at offset 0x48
    sead::SafeString mAtkBodyName_s{};
    // 0x58
    f32 mSpeed = -29.4f;
    // 0x60
    uking::act::IgnoreSmallHitDamageCallback mIgnoreSmallHitDamageCallback;
};

}  // namespace uking::action
