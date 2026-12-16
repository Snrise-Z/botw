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

// NON_MATCHING: register allocation of the this pointer and of the reaction output argument differs
// from the original.
void AssassinBossFirstRoot::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                 u64 a6) {
    mIsReactionTriggered = false;
    if (static_cast<s32>(*a1) <= 0 && static_cast<s32>(*a5) == -1)
        return;

    auto* damage_mgr = sead::DynamicCast<ksys::act::IDamageManager>(mDamageManager);
    if (!damage_mgr) {
        *a5 = 0xf;
        return;
    }

    if (uking::act::isKokkoLink(damage_mgr->getAttacker())) {
        *a5 = 0xf;
        return;
    }

    if (!damage_mgr->mActor->getASList()->x(0xe, nullptr, 0, 0, &ksys::as::startASCallback8, 0,
                                            true)) {
        *a5 = 0xf;
        return;
    }

    *a1 = 0;
    if (*a4 == 4) {
        *a1 = 0;
        *a5 = static_cast<u32>(-1);
        mShouldForceWarpAvoid = true;
        return;
    }

    *a5 = 0xc;
    if (*a4 == 3)
        mIsReactionTriggered = true;
}

}  // namespace uking::ai
