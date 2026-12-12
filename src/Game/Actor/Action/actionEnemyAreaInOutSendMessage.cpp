#include "Game/Actor/Action/actionEnemyAreaInOutSendMessage.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

EnemyAreaInOutSendMessage::EnemyAreaInOutSendMessage(const InitArg& arg)
    : AreaInOutSendMessage(arg) {}

EnemyAreaInOutSendMessage::~EnemyAreaInOutSendMessage() {
    mContactLayers.freeBuffer();
}

bool EnemyAreaInOutSendMessage::init_(sead::Heap* heap) {
    if (!AreaInOutSendMessage::init_(heap))
        return false;

    mContactLayers.tryAllocBuffer(1, heap);
    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorEnemy;
    return true;
}

// NON_MATCHING: the message type temporary is spilled to a different but equivalent stack slot,
// so the address computation and store use a different addressing form.
void EnemyAreaInOutSendMessage::onActorEnter(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (*mMessageID_s == 0)
        sendMessage(*accessor->getMessageTransceiverId(), ksys::MessageType(0x3000015), nullptr);
}

// NON_MATCHING: the message type temporary is spilled to a different but equivalent stack slot,
// so the address computation and store use a different addressing form.
void EnemyAreaInOutSendMessage::onActorLeave(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (*mMessageID_s == 0)
        sendMessage(*accessor->getMessageTransceiverId(), ksys::MessageType(0x3000016), nullptr);
}

const sead::Buffer<uking::act::ObserverContactLayer>*
EnemyAreaInOutSendMessage::getContactLayers() const {
    return &mContactLayers;
}

void EnemyAreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaInOutSendMessage::enter_(params);
}

void EnemyAreaInOutSendMessage::leave_() {
    AreaInOutSendMessage::leave_();
}

void EnemyAreaInOutSendMessage::loadParams_() {
    AreaInOutSendMessage::loadParams_();
    getStaticParam(&mMessageID_s, "MessageID");
}

void EnemyAreaInOutSendMessage::calc_() {
    AreaInOutSendMessage::calc_();
}

}  // namespace uking::action
