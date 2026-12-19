#include "Game/Actor/AI/aiMessageReceiverFortressDance.h"

#include "Game/Actor/Action/actionMessageSenderFortressDance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::action::MessageSenderFortressDance.
static constexpr u32 cMessageType = 0x080000a5;

MessageReceiverFortressDance::~MessageReceiverFortressDance() = default;

// NON_MATCHING: the compiler keeps the payload and its lock in different callee-saved slots and
// materialises the address passed to acquire() before the type check instead of right before the
// acquire() call; the calls and their arguments are identical.
bool MessageReceiverFortressDance::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload =
        static_cast<uking::action::MessageSenderFortressDance::Data*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink;
    payload->mLock.lock();
    link = payload->mProcLink;
    mValue = payload->mValue;
    payload->mLock.unlock();

    mLink.acquire(sead::DynamicCast<ksys::act::Actor>(payload->mProcLink.getProc(nullptr, nullptr)),
                  false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
