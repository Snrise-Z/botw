#pragma once

#include "Game/Actor/Action/actionForkAttackWithWeaponOrWithout.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::as {
struct ASEvent;
}

namespace uking::action {

class ForkWeaponAttackBase : public ForkAttackWithWeaponOrWithout {
    SEAD_RTTI_OVERRIDE(ForkWeaponAttackBase, ForkAttackWithWeaponOrWithout)
public:
    explicit ForkWeaponAttackBase(const InitArg& arg);
    ~ForkWeaponAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void startAttack(s32 weapon_idx, f32 value, const sead::SafeString* direction,
                             bool continuation);
    virtual void endAttack();
    virtual bool checkAttackEventStart(ksys::as::ASEvent* event);
    virtual bool checkAttackEventEnd();
    virtual s32 getWeaponIdx() const;

    // static_param at offset 0x50
    const int* mSeqBank_s{};
    // static_param at offset 0x58
    const int* mTargetBone_s{};
    // static_param at offset 0x60
    const bool* mIsNoRod_s{};
    // 0x68: whether the weapon attack has already been started by calc_.
    bool mIsAttackStarted{};
};
KSYS_CHECK_SIZE_NX150(ForkWeaponAttackBase, 0x70);

}  // namespace uking::action
