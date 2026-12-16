#pragma once

#include "Game/Actor/Action/actionAssassinBossIronBallAtkController.h"
#include "Game/Actor/Action/actionAssassinBossIronBallAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Throws the iron balls of the AssassinBoss at a target position that is rotated around the actor
/// by the static "AddAngle" parameter, whose sign is randomised for every attack.
class AssassinBossIronBallAtkWithRot : public AssassinBossIronBallAttack {
    SEAD_RTTI_OVERRIDE(AssassinBossIronBallAtkWithRot, AssassinBossIronBallAttack)
public:
    explicit AssassinBossIronBallAtkWithRot(const InitArg& arg);
    ~AssassinBossIronBallAtkWithRot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcAddAngle(sead::Vector3f* out) override;
    void calcTargetPos(sead::Vector3f* out) override;

    /// Never read or written by any decompiled function.
    /* 0x68 */ u64 _68[2]{};
    // static_param at offset 0x78
    sead::SafeString mCentralAnchorName_s{};
    // static_param at offset 0x88
    const sead::Vector3f* mAddAngle_s{};
    // 0x90
    AssassinBossIronBallAtkController mController;
    /// Mirrors the rotation of the throw; reset to a random sign by enter_.
    /* 0xf8 */ s8 mAddAngleSign{1};
};
KSYS_CHECK_SIZE_NX150(AssassinBossIronBallAtkWithRot, 0x100);

}  // namespace uking::action
