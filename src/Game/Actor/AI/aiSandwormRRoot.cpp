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

void SandwormRRoot::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    auto* damage_mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!damage_mgr)
        return;

    mActor->adjustDamage(a1, a2, a3, a4, a5, a6, damage_mgr);
}

}  // namespace uking::ai
