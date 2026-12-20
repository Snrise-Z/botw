#include "Game/Actor/AI/aiPriestBossGiantEnemyRoot.h"

namespace uking::ai {

PriestBossGiantEnemyRoot::PriestBossGiantEnemyRoot(const InitArg& arg)
    : PriestBossActorEnemyRoot(arg) {}

PriestBossGiantEnemyRoot::~PriestBossGiantEnemyRoot() = default;

bool PriestBossGiantEnemyRoot::init_(sead::Heap* heap) {
    return PriestBossActorEnemyRoot::init_(heap);
}

void PriestBossGiantEnemyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossActorEnemyRoot::enter_(params);
}

void PriestBossGiantEnemyRoot::leave_() {
    PriestBossActorEnemyRoot::leave_();
}

void PriestBossGiantEnemyRoot::DamageCallbackB::call(u32* damage, s32* impulse, u32* min_damage,
                                                     u32* reaction_type, u32* damage_type,
                                                     u64 damage_info) {
    // A negative damage type means it has already been cleared.
    if (static_cast<s32>(*damage_type) < 0)
        return;

    mIsIronBallAttack = 0;
    updateIsIronBallAttack();

    if (mIsIronBallAttack == 1) {
        *damage = 0;
        *impulse = 0;
        *min_damage = 0;
        *damage_type = -1;
        *reaction_type = -1;
    }
}

void PriestBossGiantEnemyRoot::loadParams_() {
    PriestBossActorEnemyRoot::loadParams_();
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

}  // namespace uking::ai
