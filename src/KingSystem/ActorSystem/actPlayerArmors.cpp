#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "Game/Actor/Player/actArmorBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::act {

PlayerArmorsBase::~PlayerArmorsBase() = default;

PlayerArmors::PlayerArmors(bool is_ui_player) : mTransceiver(*this), _130(is_ui_player) {}

PlayerArmors::~PlayerArmors() {
    reset();
}

// PlayerArmors only sends messages, so acknowledgements are ignored.
void PlayerArmors::handleAck(const MessageAck& ack) {}

void PlayerArmors::setActor(Actor* actor) {
    mActor = actor;
}

bool PlayerArmors::hasAncientPowUpEffect() {
    for (s32 i = 0; i < 3; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (uking::act::getArmorEffectAncientPowUp(accessor))
                return true;
        }
    }
    return false;
}

bool PlayerArmors::hasWakeWindArmorEffect() {
    // sArmorEffectNames[18] is the "WakeWind" effect.
    const sead::SafeString& effect = uking::act::sArmorEffectNames[18];

    for (s32 i = 0; i < 3; ++i) {
        if (mLinks[i].hasProc()) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mLinks[i], &accessor);
            if (uking::act::getArmorEffectEffectLevel_checkEffect(accessor, effect) > 0)
                return true;
        }
    }
    return false;
}

}  // namespace ksys::act
