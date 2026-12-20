#include "Game/Actor/AI/aiIncredibleAction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

// NON_MATCHING: pure instruction scheduling difference. The actor pointer and the callback's link
// are materialised in different callee-saved registers because this build computes the link
// address before loading the actor; the calls and the values initialised are identical.
IncredibleAction::IncredibleAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mDamageCallback.mLink.acquire(mActor, false);
}

IncredibleAction::~IncredibleAction() = default;

IncredibleAction::DamageCallback::~DamageCallback() = default;

void IncredibleAction::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                            u32* reaction_type, u32* damage_type, u64 damage_info) {
    // The damage is only applied while the incredible action animation is playing; otherwise the
    // hit is ignored.
    if (!mIsApplyDamage) {
        *damage = 0;
        return;
    }

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    // Keep the attacker alive while the damage is applied.
    auto* attacker = mgr->getAttacker();
    ksys::act::ActorLinkConstDataAccess accessor;
    if (attacker->hasProc())
        ksys::act::acquireActor(attacker, &accessor);
}

bool IncredibleAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IncredibleAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void IncredibleAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void IncredibleAction::loadParams_() {
    getStaticParam(&mIsInvincible_s, "IsInvincible");
    getStaticParam(&mIsUnmoving_s, "IsUnmoving");
    getStaticParam(&mIsNoCollide_s, "IsNoCollide");
    getStaticParam(&mIsUseIncredibleActionDCCallback_s, "IsUseIncredibleActionDCCallback");
}

}  // namespace uking::ai
