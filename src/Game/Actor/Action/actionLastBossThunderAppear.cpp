#include "Game/Actor/Action/actionLastBossThunderAppear.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Generic "something happened" signal, used by the AI message receive checks.
constexpr u32 cBasicMessageType = 0x08000004;

LastBossThunderAppear::LastBossThunderAppear(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossThunderAppear::~LastBossThunderAppear() = default;

bool LastBossThunderAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossThunderAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mAppearTime_s);

    // The attack attribute depends on the chemical element of the striking actor.
    u32 attack_attr = 2;
    if (auto* chemical = mActor->getChemicalStuff()) {
        chemical->setElementEnabled(true);
        chemical->setElementNoHit(false);

        if (chemical->mElementState == ksys::act::ElementState::Burning) {
            attack_attr = 0x202;
        } else if (chemical->mMaterial->attribute.ref() & (1 << 15)) {
            attack_attr = 0x401;
        } else if (((chemical->mMaterial->attribute.ref() & 0x108) == 0x108 &&
                    !(chemical->mElementFlags & ksys::act::ElementFlag_EnergyDisabled)) ||
                   chemical->mEnergyDensity > 0.0f) {
            attack_attr = 0x80a;
            chemical->setElementPowerEnabled(true);
        } else {
            attack_attr = 2;
        }
    }

    uking::act::addAtkBodyToWorldByName(mActor, "AtkCommon", &mActor->getMtx());

    auto* sensor = uking::act::getActorAttackSensor(mActor);
    sensor->setAttackParams(0.0f, 0x10, attack_attr, *mAttackPower_m, 100, 0, 1, -1, false,
                            *mAtMinDamage_m, *mAttackPowerForPlayer_m);

    if (auto* parent = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent())) {
        if (auto* magne = parent->getMagneComponent(); magne && !magne->isMagneGrabbed()) {
            mActor->sendMessageMaybe(*parent->getMesTransceiverId(),
                                     ksys::MessageType(cBasicMessageType), nullptr, true);
            mActor->resetConnectedCalcParent(false);
        }
    }
}

void LastBossThunderAppear::leave_() {
    uking::act::removeAtkBodyFromWorldByName(mActor, "AtkCommon");
}

void LastBossThunderAppear::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAppearTime_s, "AppearTime");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
}

void LastBossThunderAppear::calc_() {
    if (uking::act::hasAttackInfo(mActor))
        uking::act::removeAtkBodyFromWorldByName(mActor, "AtkCommon");

    mTimer.update();
    if (!(mTimer.value <= sead::Mathf::epsilon()))
        return;

    if (auto* parent = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent())) {
        if (auto* magne = parent->getMagneComponent(); magne && !magne->isMagneGrabbed()) {
            mActor->sendMessageMaybe(*parent->getMesTransceiverId(),
                                     ksys::MessageType(cBasicMessageType), nullptr, true);
        }
        mActor->resetConnectedCalcParent(false);
    }

    setFinished();
}

}  // namespace uking::action
