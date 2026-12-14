#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A loaded track block file ("trackblockNN.sav").
///
/// A block stores the player's recorded positions for a period of time. Only the header fields
/// that the loader reads are modelled for now; the records follow after it.
struct TrackBlock {
    u8 _0;            // 0x00
    u8 mBlockNumber;  // 0x01
    u8 mRecordIndex;  // 0x02
    u8 _3;            // 0x03
    u16 mPointCount;  // 0x04
};

}  // namespace uking::ui
