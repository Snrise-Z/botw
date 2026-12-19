#pragma once

#include <basis/seadTypes.h>
#include "nn/ui2d/ui2d_AnimGroupEntry.h"

// Declaration for the (not yet decompiled) nn::ui2d animation resource type used by eui::Animator.

namespace nn::ui2d {

class AnimResource {
public:
    void Set(const void* data);
    const char* GetTagName() const;
    u16 GetGroupCount() const;
    const AnimGroupEntry* GetGroupArray() const;
};

}  // namespace nn::ui2d
