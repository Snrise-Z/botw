#pragma once

#include <basis/seadTypes.h>

namespace uking::action {

/// The user data of the message that reports whether an actor is standing on the board.
struct ActorOnBoardMessage {
    /* 0x00 */ u32 mMessageKind;  // 1 for this notification
    /* 0x04 */ u32 _4;
    /* 0x08 */ bool mOnBoard;
};

}  // namespace uking::action
