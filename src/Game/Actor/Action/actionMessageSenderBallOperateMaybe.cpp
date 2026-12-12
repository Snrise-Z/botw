#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"

namespace uking::action {

// NON_MATCHING: clang tail-calls the last member's destructor and elides the store that restores
// the base class's vtable, so the generated destructor is shorter than the original.
MessageSenderBallOperateMaybe::~MessageSenderBallOperateMaybe() = default;

void* MessageSenderBallOperateMaybe::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
