#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MessageSenderBallOperateMaybe;

class AssassinBossIronBallAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AssassinBossIronBallAttack, ksys::act::ai::Action)
public:
    explicit AssassinBossIronBallAttack(const InitArg& arg);
    ~AssassinBossIronBallAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void calcAddAngle(sead::Vector3f* out);
    virtual void calcTargetPos(sead::Vector3f* out);

    // static_param at offset 0x20
    const int* mIronBallNum_s{};
    // static_param at offset 0x28
    const int* mAttackType_s{};
    // static_param at offset 0x30
    sead::SafeString mIronBallPartsName_s{};

    /// One message sender per iron ball, set up by init_.
    sead::Buffer<MessageSenderBallOperateMaybe> mSenders{};
    /// Records which iron balls have already been sent this attack.
    sead::Buffer<bool> mSentFlags{};
    /// Reset by enter_; never read by any decompiled function.
    s32 _60{};
};
KSYS_CHECK_SIZE_NX150(AssassinBossIronBallAttack, 0x68);

}  // namespace uking::action
