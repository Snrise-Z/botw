#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class TargetAttackAttitudeTgt : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetAttackAttitudeTgt, ksys::act::ai::Ai)
public:
    explicit TargetAttackAttitudeTgt(const InitArg& arg);
    ~TargetAttackAttitudeTgt() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    void setEnemyAntiAttackFlagMaybe(bool is_anti_attack);

    virtual void changeToNormal(ksys::act::ai::InlineParamPack* params);
    virtual void changeToAntiAttack(ksys::act::ai::InlineParamPack* params);

protected:
    bool isPlayerAimingAtActor() const;

    // 0x38
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};
KSYS_CHECK_SIZE_NX150(TargetAttackAttitudeTgt, 0x48);

}  // namespace uking::ai
