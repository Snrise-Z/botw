#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionOnetimeStopASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class OnetimeMoveASPlay : public OnetimeStopASPlay {
    SEAD_RTTI_OVERRIDE(OnetimeMoveASPlay, OnetimeStopASPlay)
public:
    explicit OnetimeMoveASPlay(const InitArg& arg);
    ~OnetimeMoveASPlay() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x48
    const bool* mIsChangable_s{};
    // 0x50
    ksys::VFRValue mSpeedVFR;
    // 0x5c
    sead::Vector3f mFrontDir;
};
KSYS_CHECK_SIZE_NX150(OnetimeMoveASPlay, 0x68);

}  // namespace uking::action
