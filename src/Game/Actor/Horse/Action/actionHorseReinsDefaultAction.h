#pragma once

#include "Game/Actor/Horse/Action/actionHorseReinsMultiBoneActorBind.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseReinsDefaultAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseReinsDefaultAction, ksys::act::ai::Action)
public:
    explicit HorseReinsDefaultAction(const InitArg& arg);
    ~HorseReinsDefaultAction() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Bindings for the reins and bit bones on the horse.
    // 0x20
    HorseReinsMultiBoneActorBind mBoneActorBind;
    /// Tracks the bindings to the horse and the rider's hands.
    u8 mBindingFlags{};
};
KSYS_CHECK_SIZE_NX150(HorseReinsDefaultAction, 0xf30);

}  // namespace uking::action
