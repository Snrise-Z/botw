#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d draw info. The nnware headers only
// forward-declare it, so the members used by the decompiled UI code are declared here.

namespace nn::ui2d {

class GraphicsResource;

class DrawInfo {
public:
    DrawInfo();
    virtual ~DrawInfo();

    u8 _8[0xb0];
    GraphicsResource* mGraphicsResource;  // 0xb8
};

}  // namespace nn::ui2d
