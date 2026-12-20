#define MESSAGE_SENDER_ENEMY_NOTICE_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/actMessageSenderEnemyNotice.h"

namespace uking::act {

// NON_MATCHING: the compiler materialises one extra address for the two payload links instead of
// deriving it from the pointer-advancing store; the reset calls and their order are identical.
// Codegen only.
MessageSenderEnemyNotice::~MessageSenderEnemyNotice() = default;

}  // namespace uking::act
