#include "Game/Actor/Action/actionEatAndHeal.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCureItem.h"

namespace uking::action {

// Tag that identifies the actors EatAndHeal is allowed to eat.
static constexpr u32 cEatTargetTag = 0xf535e420;

EatAndHeal::EatAndHeal(const InitArg& arg) : AnimalEatAction(arg) {}

EatAndHeal::~EatAndHeal() = default;

bool EatAndHeal::init_(sead::Heap* heap) {
    return AnimalEatAction::init_(heap);
}

void EatAndHeal::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalEatAction::enter_(params);

    ksys::act::BaseProcLink* target = mTargetActor_d;
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(target, &accessor))
        setFailed();

    if (!ksys::act::hasTag(target, cEatTargetTag))
        setFailed();
}

void EatAndHeal::leave_() {
    AnimalEatAction::leave_();
}

void EatAndHeal::loadParams_() {
    AnimalEatAction::loadParams_();
}

void EatAndHeal::calc_() {
    AnimalEatAction::calc_();
}

// NON_MATCHING: the compiler folds the constant timer index and drops the range check that
// SafeArray::operator[] would emit, and it places the ActorLinkConstDataAccess a few stack slots
// further up; the same calls, field accesses and control flow are performed otherwise.
bool EatAndHeal::applyEatEffect() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mTargetActor_d, &accessor))
        return false;

    const auto* cure_item = accessor.getGParamList()->getCureItem();
    if (!cure_item)
        return false;

    auto* actor = mActor;
    const s32 recover = cure_item->mHitPointRecover.ref();
    if (auto* life = actor->getLife()) {
        const s32 max_life = actor->getMaxLife();
        s32 new_life = *life + recover;
        *life = new_life;
        if (new_life > max_life)
            *life = max_life;
        else if (new_life < 0)
            *life = 0;
    }

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        auto* wolf = static_cast<uking::act::WolfLink*>(enemy);
        if (wolf->mFlags.isOn(1 << 10)) {
            // Stop eating and start the power-up-food cooldown timer.
            wolf->mFlags.reset(0x1c00);
            wolf->mFlags.set(0x1800);
            wolf->resetTimer(0x11);
            wolf->setTimerRate(0x11, -1.0f);
        }
        return true;
    }

    return false;
}

}  // namespace uking::action
