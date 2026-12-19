#pragma once

#include <common/aglDisplayList.h>

#include "gsys/gsysModelShaderProgram.h"

namespace gsys {

class ModelAssignRenderInfo : public ModelShaderProgram {
public:
    ModelAssignRenderInfo();
    ~ModelAssignRenderInfo() = default;

    /// The display lists the instance of the shader assignment is recorded in, one per buffer.
    agl::DisplayList* getDisplayLists() { return mDisplayLists; }

private:
    bool _10;                           // 0x10
    u8 _11[0x7];                        // 0x11
    void* _18;                          // 0x18
    agl::DisplayList mDisplayLists[3];  // 0x20
};

/// The render info of the shader assignment slots that have no shader program. It is created once
/// at start-up and shared, so it is neither allocated nor destroyed together with the shape.
extern ModelAssignRenderInfo sEmptyAssignRenderInfo;

static_assert(sizeof(ModelAssignRenderInfo) == 0x740, "ModelAssignRenderInfo size mismatch");

}  // namespace gsys
