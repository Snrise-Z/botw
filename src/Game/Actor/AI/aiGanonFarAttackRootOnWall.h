#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonFarAttackRootOnWall : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonFarAttackRootOnWall, ksys::act::ai::Ai)
public:
    explicit GanonFarAttackRootOnWall(const InitArg& arg);
    ~GanonFarAttackRootOnWall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;
    void calc_() override;

protected:
    /// The attacks the root AI can pick from.
    enum class AttackType : s32 {
        None = 0,
        Bow = 1,
        Spear = 2,
        FlameBall = 3,
        Tornado = 4,
        Lightning = 5,
        IcePillar = 6,
        Gale = 7,
        Beam = 8,
    };

    void selectAttackChild();
    void changeToThrowSpearChild();
    void changeToFlameBallChild();
    void changeToTornadoChild();
    void changeToLightningStrike();
    void changeToIcePillarChild();
    bool isAnyIronPileMagneGrabbed();
    void notifyIronPileParts();

    // static_param at offset 0x38
    const int* mPillarMax_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mViewPos_d{};
    // 0x50
    s32 mLightningStrikeCount = 0;
    // 0x54
    AttackType mAttackType = AttackType::None;
};

KSYS_CHECK_SIZE_NX150(GanonFarAttackRootOnWall, 0x58);

}  // namespace uking::ai
