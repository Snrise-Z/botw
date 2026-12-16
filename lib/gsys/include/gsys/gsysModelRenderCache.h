#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class ModelRenderUnitNW;

/// A container that holds the GPU resources (shader programs, display lists, render state) that one
/// render unit needs to draw. Only the parts needed by the render units are modelled so far.
class ModelRenderCache {
public:
    bool loadResource(const ModelRenderUnitNW* unit);

    /// The shader assignment the cache was created for. It selects the priority hint that is used
    /// together with the render unit's per-shape hints.
    u8 getShaderAssignType() const { return mShaderAssignType; }

    /// The index of the view/projection pair the cache is drawn with.
    u8 getPassViewProjIndex() const { return mPassViewProjIndex; }

private:
    u8 _00[0x21];           // 0x00
    u8 mShaderAssignType;   // 0x21
    u8 _22[0x39 - 0x22];    // 0x22
    u8 mPassViewProjIndex;  // 0x39
};

}  // namespace gsys
