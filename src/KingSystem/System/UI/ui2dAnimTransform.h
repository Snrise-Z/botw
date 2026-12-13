#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dAnimTransformBasic.h"

// Declaration for the (not yet decompiled) nn::ui2d animation transform class. Only the members
// and functions that the decompiled code needs are declared.

namespace nn::ui2d {

class AnimTransform : public AnimTransformBasic {
public:
    /// @return the animation's frame size.
    u16 GetFrameSize() const;

    void UpdateFrame(f32 frame) override;
    void SetEnabled(bool enabled) override;

    bool IsLoopData() const;
    bool IsWaitData() const;

    u64 _40 = 0;            // 0x40
    u64 _48 = 0;            // 0x48
    f32 mRate = 0;          // 0x50
    u16 _54 = 0;            // 0x54
    u8 _56 = 0;             // 0x56
    bool mEnabled = false;  // 0x57
    u64 _58 = 0;            // 0x58
};

}  // namespace nn::ui2d
