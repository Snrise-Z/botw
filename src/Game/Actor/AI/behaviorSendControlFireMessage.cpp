#include "Game/Actor/AI/behaviorSendControlFireMessage.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::behavior {

namespace {

// Message sent to every linked actor when the behavior enters.
constexpr u32 cEnterMessageType = 0x0800002c;
// Message sent to every linked actor once the ignition timer has elapsed.
constexpr u32 cCalcMessageType = 0x0800002b;

}  // namespace

SendControlFireMessage::SendControlFireMessage(const InitArg& arg) : Behavior(arg) {}

SendControlFireMessage::~SendControlFireMessage() = default;

bool SendControlFireMessage::init_(sead::Heap* heap) {
    return true;
}

// NON_MATCHING: the message type temporary is assigned a different stack slot (the original
// reserves an unused slot next to it); every instruction is otherwise identical.
void SendControlFireMessage::enter() {
    if (*mIsIgnite_s)
        return;

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    const s32 num = link_data->mObjects.size();
    for (s32 i = 0; i < num; ++i) {
        ksys::map::Object* other = link_data->mObjects[i];
        if (!other)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        other->getActorWithAccessor(accessor);
        if (!accessor.hasProc())
            continue;

        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), cEnterMessageType, nullptr,
                                 true);
    }
}

// NON_MATCHING: the ignition timer's expiry check is encoded with a different floating-point
// condition code (semantically equal except for NaN), and the message type temporary is assigned a
// different stack slot; only codegen differs.
void SendControlFireMessage::calc() {
    if (!*mIsIgnite_s)
        return;

    if (mActor->checkBasicSig()) {
        mTimer.reset(20.0f);
        return;
    }

    mTimer.update();
    if (mTimer.value > sead::Mathf::epsilon())
        return;

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    const s32 num = link_data->mObjects.size();
    for (s32 i = 0; i < num; ++i) {
        ksys::map::Object* other = link_data->mObjects[i];
        if (!other)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        other->getActorWithAccessor(accessor);
        if (!accessor.hasProc())
            continue;

        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), cCalcMessageType, nullptr,
                                 true);
    }
}

void SendControlFireMessage::leave() {}

void SendControlFireMessage::loadParams() {
    getBool(&mIsIgnite_s, "IsIgnite");
}

}  // namespace uking::behavior
