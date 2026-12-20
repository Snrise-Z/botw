#pragma once

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {

/// The board that the actor debug text is collected on. ActorDebug creates one board in
/// ActorDebug::init() and the debug text is registered on it through ksys::actorDebugAddBoard.
///
/// Only the interface and the layout that ActorDebug needs are declared here; the rest of the
/// class has not been decompiled yet.
class ActorDebugBoard {
public:
    /// Creates a board that can hold up to `max_entries` entries.
    ActorDebugBoard(s32 max_entries, sead::Heap* heap);
    virtual ~ActorDebugBoard();

    /// Updates every entry that is registered on the board.
    void update();

    u8 _8[0x10];  // 0x08
    /// The number of entries that are registered on the board.
    s32 mEntryCount;  // 0x18
    u8 _1c[0x34];     // 0x1c
};
KSYS_CHECK_SIZE_NX150(ActorDebugBoard, 0x50);

}  // namespace ksys::act
