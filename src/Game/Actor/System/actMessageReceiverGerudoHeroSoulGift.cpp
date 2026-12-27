#include "Game/Actor/System/actMessageReceiverGerudoHeroSoulGift.h"

namespace uking::act {

MessageReceiverGerudoHeroSoulGift::~MessageReceiverGerudoHeroSoulGift() = default;

bool MessageReceiverGerudoHeroSoulGift::receive(const ksys::Message& message) {
    return receiveGerudoHeroSoulGift(message);
}

}  // namespace uking::act
