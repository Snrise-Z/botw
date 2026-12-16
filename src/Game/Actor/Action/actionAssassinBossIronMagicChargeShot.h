#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MessageSenderBallOperateMaybe;

class AssassinBossIronMagicChargeShot : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AssassinBossIronMagicChargeShot, ksys::act::ai::Action)
public:
    explicit AssassinBossIronMagicChargeShot(const InitArg& arg);
    ~AssassinBossIronMagicChargeShot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mIronBallNum_s{};
    // static_param at offset 0x28
    const int* mAttackType_s{};
    // static_param at offset 0x30
    const float* mLevel2AttackLifeRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mIronBallPartsName_s{};

    /// One message sender per iron ball, set up by init_.
    sead::Buffer<MessageSenderBallOperateMaybe> mSenders{};  // 0x48
    /// Records which iron balls have already been sent this attack.
    sead::Buffer<bool> mSentFlags{};  // 0x58
    // 0x68 (unused: zero-initialised by the constructor and reset by enter_, but never read by
    //       any function in the binary; kept to preserve the class size)
    s32 _68{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossIronMagicChargeShot, 0x70);

}  // namespace uking::action
