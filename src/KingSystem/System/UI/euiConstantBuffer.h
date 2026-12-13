#pragma once

namespace nn::ui2d {
class DrawInfo;
}

// Declaration for the (not yet decompiled) eui constant buffer used by the draw info.

namespace eui {

class ConstantBuffer {
public:
    void setToDrawInfo(nn::ui2d::DrawInfo* draw_info);
};

}  // namespace eui
