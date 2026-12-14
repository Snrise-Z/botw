#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadViewport.h>
#include <math/seadBoundBox.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace agl::lyr {

class DrawMethod;

/// A rendering layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer {
public:
    Layer() = default;
    virtual ~Layer();

    SEAD_RTTI_BASE(Layer)

    DrawMethod* pushBackDrawMethod(u32 render_step, DrawMethod* method);
    DrawMethod* pushBackDrawMethod(DrawMethod* method);

    // 0x08: not decompiled yet.
    u8 _8[0x8];  // 0x08
    /// The frame buffer that this layer is rendered into.
    sead::LogicalFrameBuffer* mFrameBuffer;  // 0x10
    // 0x18: not decompiled yet.
    u8 _18[0x18];  // 0x18

    /// The viewport that this layer is rendered into.
    sead::Viewport mViewport;  // 0x30

    // 0x58: not decompiled yet.
    u8 _58[0x43];

    /// Set to 3 for layers that show debug information.
    u8 mRenderStep = 0;  // 0x9b

    // 0x9c: not decompiled yet.
    u8 _9c[0x964];

    /// The bounds that this layer is rendered into.
    sead::BoundBox2f* mScreenArea = nullptr;  // 0xa00

    // 0xa08: not decompiled yet.
    u8 _a08[0x480];
};
KSYS_CHECK_SIZE_NX150(Layer, 0xe88);

}  // namespace agl::lyr
