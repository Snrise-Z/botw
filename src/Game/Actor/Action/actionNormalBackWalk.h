#pragma once

#include "Game/Actor/Action/actionBackWalkBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class NormalBackWalk : public BackWalkBase {
    SEAD_RTTI_OVERRIDE(NormalBackWalk, BackWalkBase)
public:
    explicit NormalBackWalk(const InitArg& arg);
    ~NormalBackWalk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateMoveWhileTurning(ksys::phys::CharacterController* cc) override;
    void updateMove(ksys::phys::CharacterController* cc) override;

    /// Movement speed that is ramped towards the speed parameter every frame.
    /* 0xb0 */ ksys::VFRValue mSpeedVFR;
};
KSYS_CHECK_SIZE_NX150(NormalBackWalk, 0xc0);

}  // namespace uking::action
