#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonNearAttackOnFloorRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonNearAttackOnFloorRoot, ksys::act::ai::Ai)
public:
    explicit GanonNearAttackOnFloorRoot(const InitArg& arg);
    ~GanonNearAttackOnFloorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;
    bool isFailed() const override;
    void calc_() override;

protected:
    /// The attacks the root AI can pick from.
    enum class AttackType : s32 {
        None = 0,
        GreatSword = 1,
        SmallSword = 2,
        SideAttack = 3,
        Beam = 4,
        ShockWave = 5,
    };

    void selectAttackChild();
    void changeToGreatSwordChild();
    void changeToSmallSwordChild();
    void changeToSideAttackChild();
    void changeToShockWaveChild();

    // static_param at offset 0x38
    const float* mNearDist_s{};
    // dynamic_param at offset 0x40
    bool* mIsCounter_d{};
    // dynamic_param at offset 0x48
    bool* mIsPrevBeam_d{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    AttackType mAttackType = AttackType::None;
};

KSYS_CHECK_SIZE_NX150(GanonNearAttackOnFloorRoot, 0x60);

}  // namespace uking::ai
