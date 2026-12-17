#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResShape;

/// View of the shape object array of a g3d model object. The SDK's nn::g3d::ModelObj keeps
/// m_Shapes private and exposes no accessor for it, so gsys reads it through this view.
struct ModelObjShapeView {
    /// A single element of the shape object array. The SDK's nn::g3d::ShapeObj is modelled
    /// incompletely, so the exact element size is reconstructed here.
    struct Shape {
        const ResShape* mResShape;  // 0x00
        u8 _08[0x68 - 0x08];        // 0x08
    };

    u8 _00[0x19];
    /// True while the model's shape block buffers are split per view.
    u8 mShapeBufferSplit;  // 0x19
    u8 _1a[0x40 - 0x1a];
    Shape* mShapes;  // 0x40
};
KSYS_CHECK_SIZE_NX150(ModelObjShapeView::Shape, 0x68);

}  // namespace nn::g3d
