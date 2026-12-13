#pragma once

#include "Game/Actor/Action/actionHorseRideBase.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideStop.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class HorseRideSearch : public HorseRideBase {
    SEAD_RTTI_OVERRIDE(HorseRideSearch, HorseRideBase)
public:
    explicit HorseRideSearch(const InitArg& arg);
    ~HorseRideSearch() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

protected:
    void calc_() override;

    // 0x30: the horse searches for the target for a fixed amount of time before it can be
    // interrupted.
    ksys::Timer mTimer;
    // 0x40: sends the stop command to the horse once the search has ended.
    MessageSenderHorseRideStop mSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideSearch, 0x58);

}  // namespace uking::action
