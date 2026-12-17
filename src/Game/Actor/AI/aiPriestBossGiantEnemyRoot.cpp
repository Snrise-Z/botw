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

void PriestBossGiantEnemyRoot::DamageCallbackB::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                     u64 a6) {
    // A negative reaction type means the reaction has already been decided.
    if (static_cast<s32>(*a5) < 0)
        return;

    mIsIronBallAttack = 0;
    updateIsIronBallAttack();

    if (mIsIronBallAttack == 1) {
        *a1 = 0;
        *a2 = 0;
        *a3 = 0;
        *a5 = -1;
        *a4 = -1;
    }
}

void PriestBossGiantEnemyRoot::loadParams_() {
    PriestBossActorEnemyRoot::loadParams_();
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

}  // namespace uking::ai
