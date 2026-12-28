#include "Game/Actor/AI/aiAssassinBossFirstRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AssassinBossFirstRoot::AssassinBossFirstRoot(const InitArg& arg) : AssassinBossRootBase(arg) {}

AssassinBossFirstRoot::~AssassinBossFirstRoot() = default;

bool AssassinBossFirstRoot::init_(sead::Heap* heap) {
    return AssassinBossRootBase::init_(heap);
}

void AssassinBossFirstRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinBossRootBase::enter_(params);
}

void AssassinBossFirstRoot::leave_() {
    AssassinBossRootBase::leave_();
}

void AssassinBossFirstRoot::loadParams_() {
    AssassinBossRootBase::loadParams_();
}

bool AssassinBossFirstRoot::shouldForceWarpAvoid() {
    return mDamageCallback.mShouldForceWarpAvoid;
}

void AssassinBossFirstRoot::changeToForceWarpAvoid() {
    AssassinBossRootBase::changeToForceWarpAvoid();
    mDamageCallback.mShouldForceWarpAvoid = false;
    mDamageCallback.mIsReactionTriggered = false;
}

// NON_MATCHING: register allocation of the this pointer and of the reaction output argument differs
// from the original.
void AssassinBossFirstRoot::DamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                 u32* reaction_type, u32* damage_type,
                                                 u64 damage_info) {
    mIsReactionTriggered = false;
    if (static_cast<s32>(*damage) <= 0 && static_cast<s32>(*damage_type) == -1)
        return;

    auto* damage_mgr = sead::DynamicCast<ksys::act::IDamageManager>(mDamageManager);
    if (!damage_mgr) {
        *damage_type = 0xf;
        return;
    }

    if (uking::act::isKokkoLink(damage_mgr->getAttacker())) {
        *damage_type = 0xf;
        return;
    }

    if (!damage_mgr->mActor->getASList()->invokeSequenceCallback(
            0xe, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true)) {
        *damage_type = 0xf;
        return;
    }

    *damage = 0;
    if (*reaction_type == 4) {
        *damage = 0;
        *damage_type = static_cast<u32>(-1);
        mShouldForceWarpAvoid = true;
        return;
    }

    *damage_type = 0xc;
    if (*reaction_type == 3)
        mIsReactionTriggered = true;
}

}  // namespace uking::ai
