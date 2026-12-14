#pragma once

#include "Game/Actor/Action/actionTargetCircleWalk.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianMiniGuardSideWalk : public TargetCircleWalk {
    SEAD_RTTI_OVERRIDE(GuardianMiniGuardSideWalk, TargetCircleWalk)
public:
    explicit GuardianMiniGuardSideWalk(const InitArg& arg);
    ~GuardianMiniGuardSideWalk() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    void changeASOnAllSlots();

protected:
    // static_param at offset 0x80
    const int* mASSlot_s{};
    // static_param at offset 0x88
    sead::SafeString mASName_s{};
};
KSYS_CHECK_SIZE_NX150(GuardianMiniGuardSideWalk, 0x98);

}  // namespace uking::action
