#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::mii {

/// Holds the material animation names and playback state used to drive the Hylian-specific
/// facial features (eyelashes) of a Mii.
class HylianInfo {
public:
    HylianInfo();
    virtual ~HylianInfo();

    s32 getColorIndex() const { return mColorIndex; }

private:
    /// Number of entries in mNames.
    s32 mNumNames = 0;  // 0x8

    /// Array of material animation names; grown as needed by the eyelash setup code.
    sead::FixedSafeString<32>* mNames = nullptr;  // 0x10

    /// Colour/albedo index appended to every generated name.
    s32 mColorIndex = 0;  // 0x18

    /// Material animation key currently bound, or -1 if none.
    s32 mMaterialAnmKey = -1;  // 0x1c

    f32 mAnmFrame = 0.0f;       // 0x20
    f32 mAnmFrameLimit = 7.0f;  // 0x24
    s32 mAnmState = 0;          // 0x28
    bool mIsAnimating = false;  // 0x2c
    f32 mAnmTimer = 0.0f;       // 0x30
};
KSYS_CHECK_SIZE_NX150(HylianInfo, 0x38);

}  // namespace ksys::mii
