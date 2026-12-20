#include "Game/Actor/AI/aiSandwormRRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::ai {

SandwormRRoot::SandwormRRoot(const InitArg& arg) : EnemyRoot(arg) {}

SandwormRRoot::~SandwormRRoot() = default;

bool SandwormRRoot::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void SandwormRRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void SandwormRRoot::leave_() {
    EnemyRoot::leave_();
}

void SandwormRRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mSandOffset_s, "SandOffset");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mWeakChimicalDamageRate_s, "WeakChimicalDamageRate");
}

void SandwormRRoot::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                         u32* reaction_type, u32* damage_type, u64 damage_info) {
    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!damage_mgr)
        return;

    mActor->adjustDamage(damage, impulse, min_damage, reaction_type, damage_type, damage_info,
                         damage_mgr);
}

}  // namespace uking::ai
