#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dAnimTransformBasic.h"
#include "KingSystem/Utils/Types.h"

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
};
KSYS_CHECK_SIZE_NX150(AnimTransform, 0x40);

}  // namespace nn::ui2d
