#pragma once

#include "Game/Actor/actMoveTrigger.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Makes an enemy put away its current weapon and equip another one.
class EnemyChangeWeapon : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EnemyChangeWeapon, ksys::act::ai::Action)
public:
    explicit EnemyChangeWeapon(const InitArg& arg);
    ~EnemyChangeWeapon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// The phases the weapon change goes through.
    enum class State : s32 {
        None = 0,
        ReleaseCurrentWeapon = 1,
        SwapWeaponActors = 2,
        EquipNewWeapon = 3,
    };

    void calcReleaseCurrentWeapon();
    void calcSwapWeaponActors();
    void calcEquipNewWeapon();
    void holdWeaponInPlaceMaybe(s32 index);

    // aitree_variable at offset 0x20
    int* mEquipWeaponBufIndex_a{};
    // aitree_variable at offset 0x28
    void* mPriestBossMetaAIUnit_a{};

    /// Move triggers that hold the weapon actors in place while they are changed.
    /* 0x30 */ uking::act::MoveTrigger mMoveTriggers[2];
    /// The enemy weapon slot the current weapon was found in; -1 if there is none.
    /* 0x70 */ s32 mWeaponSlotIndex;
    /// The enemy weapon slot the weapon to equip is taken from.
    /* 0x74 */ s32 mEquipIndex;
    /* 0x78 */ State mState;
};
KSYS_CHECK_SIZE_NX150(EnemyChangeWeapon, 0x80);

}  // namespace uking::action
