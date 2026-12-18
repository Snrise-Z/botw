#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The user data of the message that reports whether an actor is standing on the board.
/// AirOctaMgr is one of the senders of message 0x080000c8 with this payload; the layout was
/// inferred from ObjBoardWoodTriangle01::handleMessage_.
struct ActorOnBoardMessage {
    /* 0x00 */ u32 mMessageKind{};  // 1 for the on-board notification
    /* 0x04 */ u32 mValue{};
    /* 0x08 */ bool mOnBoard{};
};
KSYS_CHECK_SIZE_NX150(ActorOnBoardMessage, 0xc);

}  // namespace uking::action
