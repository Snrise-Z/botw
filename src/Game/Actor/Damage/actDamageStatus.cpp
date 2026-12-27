#include "Game/Actor/Damage/actDamageStatus.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"

namespace uking::act {

bool DamageStatus::init(sead::Heap* heap) {
    return true;
}

void DamageStatus::reset() {}

void DamageStatus::update() {
    if (mActorFlags.isOff(3))
        updateStatus();
    mActorFlags.reset(0x24);
}

bool DamageStatus::receiveMessage(const ksys::Message& message) {
    return false;
}

bool DamageStatus::isStatusUpdateSuspended() {
    return false;
}

void DamageStatus::updateStatus() {}

void DamageStatus::setChemicalImmune(bool immune) {}

void DamageStatus::startStatus(s32 status) {}

void DamageStatus::endStatus(s32 status) {}

const ksys::res::DamageParam* DamageStatus::getDamageParam() const {
    if (!mOwner)
        return nullptr;
    const auto* param = mOwner->getParam();
    return param ? param->getRes().mDamageParam : nullptr;
}

void DamageStatus::addLifeClamped(s32 amount) {
    auto* owner = mOwner;
    if (auto* life = owner->getLife()) {
        const s32 max_hp = owner->getMaxHp();
        // The sum is a 32-bit value before either bound is tested.
        *life = s32(u32(*life) + u32(amount));
        if (*life > max_hp)
            *life = max_hp;
        else if (*life < 0)
            *life = 0;
    }
}

void DamageStatus::endEnvironmentStatuses() {
    for (s32 status = 7; status <= 10; ++status)
        endStatus(status);
}

void DamageStatus::endCurseStatus() {
    endStatus(11);
}

void DamageStatus::setInvincible(bool invincible) {
    if (invincible) {
        if (mActorFlags.isOnBit(0))
            return;
        for (s32 status = 0; status < 12; ++status)
            endStatus(status);
    } else if (mActorFlags.isOffBit(0)) {
        return;
    }

    setChemicalImmune(invincible);
    mActorFlags.changeBit(0, invincible);
}

}  // namespace uking::act
