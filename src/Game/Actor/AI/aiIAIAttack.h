#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class IAIAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IAIAttack, ksys::act::ai::Ai)
public:
    explicit IAIAttack(const InitArg& arg);
    ~IAIAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;

    /// Writes the target position offset to the left or right by "OffsetLR" if there is a clear
    /// line of sight to it on the nav mesh.
    [[gnu::noinline]] void checkNavLineOfSightToLROffsetTargetPos(sead::Vector3f* out);

    /// Changes to the "駆け寄り" (run up) child.
    virtual void changeToRunUp(const sead::Vector3f& pos);
    /// Changes to the "斬り付け" (slash) child.
    virtual void changeToSlashChild(const sead::Vector3f& pos);
    /// @returns whether the target is within reach of the actor's weapon.
    virtual bool isTargetWithinAttackRange(const sead::Vector3f&);
    /// @returns whether the target is outside of the actor's tired (attack) angle.
    virtual bool isTargetOutsideFrontAngle();

    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mOffsetLR_s{};
    // static_param at offset 0x48
    const float* mCloseDistLR_s{};
    // static_param at offset 0x50
    const float* mClsoeDistFB_s{};
    // static_param at offset 0x58
    const float* mTiredAngle_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x68
    const bool* mIsAbleSkipNear_s{};
};
KSYS_CHECK_SIZE_NX150(IAIAttack, 0x70);

}  // namespace uking::ai
