#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameter.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::mii {

/// Rotation amount applied when a body part is scaled to one of the Mii body shapes.
class Netfp2 {
public:
    Netfp2();

    struct Block {
        agl::utl::Parameter<f32> mSlim;      // 0x0
        agl::utl::Parameter<f32> mNormal;    // 0x20
        agl::utl::Parameter<f32> mFat;       // 0x40
        agl::utl::Parameter<f32> mTallSlim;  // 0x60
        agl::utl::Parameter<f32> mTall;      // 0x80
        agl::utl::Parameter<f32> mTallFat;   // 0xa0
    };

    Block mBlocks[4];
};
KSYS_CHECK_SIZE_NX150(Netfp2, 0x300);

}  // namespace ksys::mii
