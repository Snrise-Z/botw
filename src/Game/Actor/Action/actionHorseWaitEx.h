#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Looks for the position of the player the horse's awareness has detected and writes it to
/// @a pos. The return value describes which position was found (0 when there is none).
s32 getAwarenessPlayerPosMaybe(ksys::act::ai::ActionBase* action, sead::Vector3f* pos);

class HorseWaitEx : public HorseWaitAction {
    SEAD_RTTI_OVERRIDE(HorseWaitEx, HorseWaitAction)
public:
    explicit HorseWaitEx(const InitArg& arg);
    ~HorseWaitEx() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mKeepFrame_s{};
    // 0x68: frames the horse has been looking at the player.
    f32 mLookAtTimer{};
    // 0x6c: the kind of player position the horse is looking at, or 0 when it is looking at
    // nothing.
    s32 mLookAtState{};
    // 0x70: the position the horse is looking at.
    sead::Vector3f mLookAtPos{};
};
KSYS_CHECK_SIZE_NX150(HorseWaitEx, 0x80);

}  // namespace uking::action
