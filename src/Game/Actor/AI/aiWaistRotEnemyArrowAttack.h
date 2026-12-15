#pragma once

#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WaistRotEnemyArrowAttack : public EnemyBaseArrowAttack {
    SEAD_RTTI_OVERRIDE(WaistRotEnemyArrowAttack, EnemyBaseArrowAttack)
public:
    explicit WaistRotEnemyArrowAttack(const InitArg& arg);
    ~WaistRotEnemyArrowAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToAttackChild() override;
    void updateChildTargetPos() override;
    void updateExtraMaybe() override;

    // static_param at offset 0x50
    const int* mRandomPredictFrame_s{};
    // 0x58
    sead::Vector3f mTargetVelocity{0, 0, 0};
    // 0x64
    f32 mPredictTime{};
};
KSYS_CHECK_SIZE_NX150(WaistRotEnemyArrowAttack, 0x68);

}  // namespace uking::ai
