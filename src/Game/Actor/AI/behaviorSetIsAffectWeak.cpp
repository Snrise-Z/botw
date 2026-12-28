#include "Game/Actor/AI/behaviorSetIsAffectWeak.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

namespace {
constexpr u16 WeakPointDamageFlag = 1 << 3;

void setWeakPointDamageEnabled(act::DamageMgr& mgr, bool enabled) {
    mgr.mCounterFlags = enabled ? mgr.mCounterFlags | WeakPointDamageFlag :
                                  mgr.mCounterFlags & ~WeakPointDamageFlag;
}
}  // namespace

SetIsAffectWeak::SetIsAffectWeak(const InitArg& arg) : Behavior(arg) {}

SetIsAffectWeak::~SetIsAffectWeak() = default;

bool SetIsAffectWeak::init_(sead::Heap* heap) {
    return true;
}

void SetIsAffectWeak::enter() {
    if (auto* mgr = sead::DynamicCast<act::DamageMgr>(mActor->getDamageMgr())) {
        mWasWeakPointDamageEnabled = (mgr->mCounterFlags & WeakPointDamageFlag) != 0;
        setWeakPointDamageEnabled(*mgr, *mIsAffect);
    }
}

void SetIsAffectWeak::calc() {}

void SetIsAffectWeak::leave() {
    if (auto* mgr = sead::DynamicCast<act::DamageMgr>(mActor->getDamageMgr()))
        setWeakPointDamageEnabled(*mgr, mWasWeakPointDamageEnabled);
}

void SetIsAffectWeak::loadParams() {
    getBool(&mIsAffect, "IsAffect");
}

}  // namespace uking::behavior
