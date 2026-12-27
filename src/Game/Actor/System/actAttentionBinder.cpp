#include "Game/Actor/System/actAttentionBinder.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actRearmingAttentionBinder.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

void AttentionBinder::resetPayload() {
    mIsAttending = false;
}

void RearmingAttentionBinder::resetPayload() {
    AttentionBinder::resetPayload();
    mIsGetItemDemoTriggered = false;
    mIsBuyMessageSent = false;
}

bool AttentionBinder::receive(const ksys::Message& message) {
    if (message.getType().value != static_cast<u32>(mActionCode))
        return false;

    mLink = PlayerInfo::getSomeProcLink();

    const bool* is_attending = static_cast<const bool*>(message.getUserData());
    mIsAttending = is_attending ? *is_attending : false;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

bool AttentionBinder::receiveAnyPlayerAttentionMessageMaybe(const ksys::Message& message) {
    // The player attention messages use the contiguous AttActionCode range [None, Dummy].
    const s32 min = static_cast<s32>(ksys::act::AttActionCode::None) - 1;
    const s32 max = static_cast<s32>(ksys::act::AttActionCode::Dummy) + 1;
    if (static_cast<s32>(message.getType().value) > min &&
        static_cast<s32>(message.getType().value) < max) {
        mLink = PlayerInfo::getSomeProcLink();
        mReceived = true;
        mSource = message.getSource();
        return true;
    }
    return false;
}

void AttentionBinder::selectActionCodeFromClients(ksys::act::Actor* actor) {
    if (mActionCode != ksys::act::AttActionCode::Dummy)
        return;

    ksys::act::ActorAttention* attention = actor->getAttention();
    if (!attention)
        return;

    for (s32 i = 0; i < attention->getNumClients(); ++i) {
        ksys::act::AttClient* client = attention->getClientByIdx(i);
        if (!client->isEnabled())
            continue;

        const ksys::act::AttActionCode code = client->getActionCode();
        switch (code) {
        case ksys::act::AttActionCode::Pick:
        case ksys::act::AttActionCode::Catch:
        case ksys::act::AttActionCode::CheckCatch:
        case ksys::act::AttActionCode::CatchWeapon:
        case ksys::act::AttActionCode::Skin:
        case ksys::act::AttActionCode::Buy:
        case ksys::act::AttActionCode::Display:
        case ksys::act::AttActionCode::DisplayBow:
        case ksys::act::AttActionCode::DisplayShield:
        case ksys::act::AttActionCode::PickUp:
        case ksys::act::AttActionCode::PullOut:
            mActionCode = code;
            return;
        default:
            break;
        }
    }
}

}  // namespace uking::act
