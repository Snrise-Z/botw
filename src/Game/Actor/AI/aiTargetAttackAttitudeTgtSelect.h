#pragma once

#include "Game/Actor/AI/aiTargetAttackAttitudeTgt.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetAttackAttitudeTgtSelect : public TargetAttackAttitudeTgt {
    SEAD_RTTI_OVERRIDE(TargetAttackAttitudeTgtSelect, TargetAttackAttitudeTgt)
public:
    explicit TargetAttackAttitudeTgtSelect(const InitArg& arg);
    ~TargetAttackAttitudeTgtSelect() override;

    void calc_() override;
    void loadParams_() override;
    void changeToNormal(ksys::act::ai::InlineParamPack* params) override;
    void changeToAntiAttack(ksys::act::ai::InlineParamPack* params) override;

protected:
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(TargetAttackAttitudeTgtSelect, 0x50);

}  // namespace uking::ai
