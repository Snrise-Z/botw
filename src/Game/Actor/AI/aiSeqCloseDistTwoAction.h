#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqCloseDistTwoAction : public SeqTwoAction {
    SEAD_RTTI_OVERRIDE(SeqCloseDistTwoAction, SeqTwoAction)
public:
    explicit SeqCloseDistTwoAction(const InitArg& arg);
    ~SeqCloseDistTwoAction() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool shouldChangeToSecondAction() const override;

    // static_param at offset 0x50
    const int* mWeaponIdx_s{};
    // static_param at offset 0x58
    const float* mCloseDist_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // 0x68
    bool mIsClose{};
};
KSYS_CHECK_SIZE_NX150(SeqCloseDistTwoAction, 0x70);

}  // namespace uking::ai
