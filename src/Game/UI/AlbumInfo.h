#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

// Only the layout is known so far: the class is filled in by its own decompilation task.
// AlbumInfo::AlbumInfo() zeroes everything and sets the album picture indices (at 0x3c) to -1.
class AlbumInfo {
public:
    AlbumInfo();

    /// Applies every flag change that is pending in this object to the game data.
    void applyToGameData();
    /// Collects the flag changes needed for the game clear save.
    void saveSysStep1E();

private:
    u8 _00;                    // 0x00
    u8 _01[3];                 // 0x01
    u32 _04[14];               // 0x04
    u8 mPictureIndices[0xc0];  // 0x3c
};
KSYS_CHECK_SIZE_NX150(AlbumInfo, 0xfc);

}  // namespace uking::ui
