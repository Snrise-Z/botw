#pragma once

#include <math/seadVectorFwd.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HorseRideBase;

/// Returns whether the AS selected by the action's static parameters has finished playing.
bool isFinishedParamAS(const HorseRideBase* action);

/// Plays @a as_name on the action's actor and synchronises the second AS slot.
void setASAndSyncSecondSlot(HorseRideBase* action, const char* as_name, bool sync_second_slot);

/// Makes the action's actor look at @a pos using its bone control.
void setBoneControlLookAtPosFlag(HorseRideBase* action, const sead::Vector3f* pos);

/// Stops the action's actor from looking at a position or using the look-at position flag.
void clearBoneControlLookAtAndPosFlag(HorseRideBase* action);

class HorseRideBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseRideBase, ksys::act::ai::Action)
public:
    explicit HorseRideBase(const InitArg& arg);
    ~HorseRideBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mUpperBodyASSlot_s{};
    // static_param at offset 0x28
    const int* mLowerBodyASSlot_s{};
};

}  // namespace uking::action
