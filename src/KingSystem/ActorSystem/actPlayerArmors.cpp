#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "Game/Actor/Player/actArmorEffect.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::act {

PlayerArmors::PlayerArmors(bool is_ui_player) : mTransceiver(this), mIsUiPlayer(is_ui_player) {}

PlayerArmors::~PlayerArmors() {
    reset();
}

// PlayerArmors only sends messages, so acknowledgements are ignored.
void PlayerArmors::handleAck(const MessageAck& ack) {}

void PlayerArmors::setActor(Actor* actor) {
    mActor = actor;
}

void PlayerArmors::reset() {
    for (s32 i = 0; i < 6; ++i) {
        if (mHandles[i].isAllocatedOrFailed())
            mHandles[i].deleteProc();

        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i], &accessor);
        if (!hasDoNotDeleteFlag(&accessor))
            accessor.deleteLater(BaseProc::DeleteReason::Normal);
        mLinks[i].reset();
    }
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
