#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ShootingEnemyBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(ShootingEnemyBattle, EnemyBattle)
public:
    explicit ShootingEnemyBattle(const InitArg& arg);
    ~ShootingEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool canAttack() override;
    bool isTargetInAttackAngle() override;
    void changeToBattleAttack() override;

    /// @returns whether the actor is currently outside the camera's view. When the actor is in
    /// hide mode it always counts as out of view.
    virtual bool isOutOfCameraView();

    /// Picks a random offset on the side of the screen the actor is outside of and stores it in
    /// @a offset. Used by the out-of-camera attack child.
    void calcRandomSideOutScreenAttackOffset(sead::Vector3f* offset);

protected:
    /// Switches to the "画面外攻撃" (out-of-camera attack) child, after picking a random side
    /// offset for the target position, and counts the attack.
    void changeToOffScreenAttackChild();

    // static_param at offset 0x90
    const int* mOutScreenAttackNum_s{};
    // static_param at offset 0x98
    const float* mOutScreenDist_s{};
    // static_param at offset 0xa0
    const float* mOutScrnAtkOffset_s{};
    // static_param at offset 0xa8
    const float* mOutScrnAtkOffsetY_s{};
    /// Number of out-of-camera attacks the actor has performed so far.
    // 0xb0
    s32 mOutScreenAttackCount{};
    /// Whether the actor has been seen inside the camera's view; once set it stays set.
    // 0xb4
    bool mIsInCameraView{};
    /// Offset added to the target position while setting up an out-of-camera attack.
    // 0xb8
    sead::Vector3f mOutScreenAttackOffset;
};
KSYS_CHECK_SIZE_NX150(ShootingEnemyBattle, 0xc8);

}  // namespace uking::ai
