#pragma once

#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A star in the night sky.
class Star : public sead::hostio::Node {
public:
    Star();
    ~Star();

private:
    /// Releases the star's buffers and uniform blocks.
    void clear();

    u8 _08[0xa0 - 0x08];  // 0x08
    u8 mHasResources;     // 0xa0
};
KSYS_CHECK_SIZE_NX150(Star, 0xa8);

}  // namespace ksys::gfx
