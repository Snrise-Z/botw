#pragma once

#include "Game/Actor/Action/actionPlayASForTimeline.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayASForTimelineWithSword : public PlayASForTimeline {
    SEAD_RTTI_OVERRIDE(PlayASForTimelineWithSword, PlayASForTimeline)
public:
    explicit PlayASForTimelineWithSword(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sets the active state of the player's first weapon slot to @a is_hold.
    __attribute__((always_inline)) void setIsHold(bool is_hold) {
        auto* actor = mActor;
        if (!sead::IsDerivedFrom<uking::act::Player>(actor))
            return;

        if (is_hold)
            actor->getWeapons()->setSlotActive(0, true);
        else
            actor->getWeapons()->setSlotActive(0, false);
    }

    // dynamic_param at offset 0xb8
    bool* mIsHold_d{};
};
KSYS_CHECK_SIZE_NX150(PlayASForTimelineWithSword, 0xc0);

}  // namespace uking::action
