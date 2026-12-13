#pragma once

#include <common/aglDisplayList.h>

#include "gsys/gsysModelShaderProgram.h"

namespace gsys {

class ModelAssignRenderInfo : public ModelShaderProgram {
public:
    ModelAssignRenderInfo();
    ~ModelAssignRenderInfo();

private:
    bool _10;                           // 0x10
    u8 _11[0x7];                        // 0x11
    void* _18;                          // 0x18
    agl::DisplayList mDisplayLists[3];  // 0x20
};

static_assert(sizeof(ModelAssignRenderInfo) == 0x740, "ModelAssignRenderInfo size mismatch");

}  // namespace gsys
