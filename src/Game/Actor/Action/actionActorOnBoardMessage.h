#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The user data of the message that reports whether an actor is standing on the board.
/// Inferred from ObjBoardWoodTriangle01::handleMessage_; no sender or receiver for message
/// 0x080000c8 has been decompiled yet, so the layout is provisional.
struct ActorOnBoardMessage {
    /* 0x00 */ u32 mMessageKind{};  // 1 for the on-board notification
    /* 0x04 */ u32 mValue{};
    /* 0x08 */ bool mOnBoard{};
};
KSYS_CHECK_SIZE_NX150(ActorOnBoardMessage, 0xc);

}  // namespace uking::action
