#include "Game/Actor/Action/actionWolfLinkAmiiboWarp.h"

#include "Game/Actor/System/actWolfLinkMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::action {

// NON_MATCHING: the stores that initialise the message sender are scheduled in a different
// order; the values written and the layout are identical.
WolfLinkAmiiboWarp::WolfLinkAmiiboWarp(const InitArg& arg)
    : ksys::act::ai::Action(arg), mMsgSender(*getActor()) {}

WolfLinkAmiiboWarp::~WolfLinkAmiiboWarp() = default;

bool WolfLinkAmiiboWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the target position is copied as one wider and one narrower transfer and the
// manager pointer is loaded in a different order; the values written are identical.
void WolfLinkAmiiboWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* mgr = WolfLinkMgr::instance();
    mgr->getWarpPos() = *mTargetPos_d;

    mMsgSender.mLock.lock();
    mMsgSender.mWarpType = 3;
    mMsgSender.mLock.unlock();

    mMsgSender.sendMessage(mgr->getMsgTransceiverId(), true);
}

void WolfLinkAmiiboWarp::leave_() {
    ksys::act::ai::Action::leave_();
}

void WolfLinkAmiiboWarp::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void WolfLinkAmiiboWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

bool WolfLinkAmiiboWarp::handleAck_(const ksys::MessageAck& ack) {
    if (ack.getType().value != MessageSenderWolfLinkWarp::cMessageType)
        return false;

    setFinished();
    return true;
}

}  // namespace uking::action
