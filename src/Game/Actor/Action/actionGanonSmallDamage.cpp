#include "Game/Actor/Action/actionGanonSmallDamage.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actLastBoss.h"

namespace uking::action {

GanonSmallDamage::GanonSmallDamage(const InitArg& arg) : SmallDamageBase(arg) {}

// NON_MATCHING: KnockBackHitImpactForce's destructor is out-of-line, so the compiler emits an
// extra vtable-pointer store and tail-calls the base destructor instead of folding it;
// the destruction performed is identical.
GanonSmallDamage::~GanonSmallDamage() {
    asm("");
}

bool GanonSmallDamage::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

bool GanonSmallDamage::isFinished() const {
    return isFinishedAS(0, 0);
}

void GanonSmallDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
    mFlags.reset(Flag::Changeable);

    if (auto* boss = sead::DynamicCast<act::LastBoss>(mActor)) {
        if (boss->mBattleState == act::LastBoss::BattleState::Wall)
            playAS(mUpAS_s.cstr(), false, 0, 0, -1.0f);
        else
            playAS(mAS_s.cstr(), false, 0, 0, -1.0f);
    }
}

void GanonSmallDamage::leave_() {
    SmallDamageBase::leave_();
}

void GanonSmallDamage::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mUpAS_s, "UpAS");
    getStaticParam(&mAS_s, "AS");
}

void GanonSmallDamage::calc_() {
    SmallDamageBase::calc_();
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
