#pragma once

#include <container/seadBuffer.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A light source that turns on once the player has used a cooking pot.
class CookSetLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(CookSetLocationalLight, LocationalLight)
public:
    CookSetLocationalLight();
    ~CookSetLocationalLight() override;

private:
    u32 mState = 0;                   // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    sead::Buffer<f32> mBuffer;        // 0xd8
    // Pairs of f32 parameters; the original stores each pair as one 64-bit word.
    u64 _e8 = 0;                // 0xe8
    f32 _f0 = 0.0f;             // 0xf0
    f32 _f4 = 5.0f;             // 0xf4
    f32 _f8 = 0.0f;             // 0xf8
    f32 _fc = 0.0f;             // 0xfc
    f32 _100 = 1.0f;            // 0x100
    f32 _104 = 0.0f;            // 0x104
    f32 mRadius = 0.3f;         // 0x108
    f32 _10c = 0.0f;            // 0x10c
    f32 _110 = 1.0f;            // 0x110
    f32 _114 = 1.0f;            // 0x114
    u64 _118 = 0;               // 0x118
    void* mListNode = nullptr;  // 0x120
    u32 _128 = 0;               // 0x128
};
KSYS_CHECK_SIZE_NX150(CookSetLocationalLight, 0x130);

}  // namespace ksys::gfx
