#include "Game/Actor/System/actMessageSenderAttackHadNoEffect.h"

namespace uking::act {

// NON_MATCHING: clang elides the store of MessageSender's vtable pointer at the end of the
// destructor (it considers the store dead) and tail-calls the payload's BaseProcLink destructor.
MessageSenderAttackHadNoEffect::~MessageSenderAttackHadNoEffect() = default;

void* MessageSenderAttackHadNoEffect::getUserData() {
    return &mPayload;
}

}  // namespace uking::act
