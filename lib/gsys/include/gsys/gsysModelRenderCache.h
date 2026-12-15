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

private:
    u8 _00[0x21];          // 0x00
    u8 mShaderAssignType;  // 0x21
};

}  // namespace gsys
