#pragma once

#include "Game/Actor/Action/actionPlayASForDemo.h"
#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayASForDemoWithSword : public PlayASForDemo {
    SEAD_RTTI_OVERRIDE(PlayASForDemoWithSword, PlayASForDemo)
public:
    explicit PlayASForDemoWithSword(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sets the active state of the player's weapon slots to @a is_hold.
    __attribute__((always_inline)) void setIsHold(bool is_hold) {
        auto* actor = mActor;
        if (!sead::IsDerivedFrom<uking::act::Player>(actor))
            return;

        if (is_hold) {
            actor->getWeapons()->setSlotActive(0, true);
            if (actor->getWeapons()->getProcLink(1).hasProc())
                actor->getWeapons()->setSlotActive(1, true);
        } else {
            actor->getWeapons()->setSlotActive(0, false);
            if (actor->getWeapons()->getProcLink(1).hasProc())
                actor->getWeapons()->setSlotActive(1, false);
        }
    }

    // dynamic_param at offset 0xb0
    bool* mIsHold_d{};
};
KSYS_CHECK_SIZE_NX150(PlayASForDemoWithSword, 0xb8);

}  // namespace uking::action
