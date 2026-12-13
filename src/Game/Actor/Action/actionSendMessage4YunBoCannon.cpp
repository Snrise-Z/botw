#include "Game/Actor/Action/actionSendMessage4YunBoCannon.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SendMessage4YunBoCannon::SendMessage4YunBoCannon(const InitArg& arg) : SendMessage(arg) {}

SendMessage4YunBoCannon::~SendMessage4YunBoCannon() = default;

bool SendMessage4YunBoCannon::init_(sead::Heap* heap) {
    return SendMessage::init_(heap);
}

void SendMessage4YunBoCannon::enter_(ksys::act::ai::InlineParamPack* params) {
    SendMessage::enter_(params);
}

void SendMessage4YunBoCannon::leave_() {
    SendMessage::leave_();
}

void SendMessage4YunBoCannon::loadParams_() {
    SendMessage::loadParams_();
    getStaticParam(&mMsgType_s, "MsgType");
}

void SendMessage4YunBoCannon::calc_() {
    SendMessage::calc_();
}

// NON_MATCHING: the compiler lays the message-type comparisons and their common tail out in a
// different order (it tests the zero case first); message selection, checks and calls are
// identical. Codegen only.
void SendMessage4YunBoCannon::doSendMessage() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::Actor* actor = getActor();

    const auto send = [&](u32 message_type) {
        ksys::act::BaseProcLink* link = &actor->getCreateArgBaseProcLink();
        if (!link->hasProc())
            return;

        ksys::act::acquireActor(link, &accessor);
        actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                ksys::MessageType(message_type), nullptr, true);
    };

    if (*mMsgType_s == 2)
        send(0x08000068);
    else if (*mMsgType_s == 1)
        send(0x08000066);
    else if (*mMsgType_s == 0)
        send(0x08000067);
}

}  // namespace uking::action
