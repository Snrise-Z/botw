#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Graphics/gsysLayer.h"

namespace uking {

/// The layer that is used for debug rendering.
class DebugLayer : public gsys::Layer {
public:
    SEAD_RTTI_OVERRIDE(DebugLayer, gsys::Layer)

    void doInitialize();
    s32 getRenderStepNum() const;
    sead::SafeString getRenderStepName(s32 index) const;

private:
    struct RenderStepNameTable {
        s32 count;                // 0x00
        sead::SafeString* names;  // 0x08
    };

    __attribute__((visibility("hidden"))) static sead::SafeString sRenderStepNameArray[3];
    __attribute__((visibility("hidden"))) static RenderStepNameTable sRenderStepNames;

    s32 _e88 = -1;                     // 0xe88
    agl::lyr::DrawMethod mDrawMethod;  // 0xe90
};

}  // namespace uking
