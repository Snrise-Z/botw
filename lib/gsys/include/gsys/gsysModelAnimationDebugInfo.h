#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class ModelAnimationDebugInfo {
public:
    ~ModelAnimationDebugInfo();

private:
    // The class embeds two nn::g3d::SkeletalAnimObj objects, which have not been decompiled yet.
    u8 _00[0x70];              // 0x00
    u8* mSkeletalAnimBuffer0;  // 0x70
    u8 _78[0x110 - 0x78];      // 0x78
    u8* mSkeletalAnimBuffer1;  // 0x110
    u8 _118[0x150 - 0x118];    // 0x118
};

}  // namespace gsys
