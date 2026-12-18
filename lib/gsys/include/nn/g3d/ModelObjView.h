#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class MaterialObj;
class ResShape;
class SkeletonObj;
class Sphere;

/// View of the object pointers that a g3d model object holds. The SDK's nn::g3d::ModelObj keeps
/// them private and exposes only a subset of them through accessors, so gsys reads the rest
/// through this view. The leading resource pointer is modelled by ModelObjResView.
struct ModelObjView {
    /// A single element of the shape object array. The SDK's nn::g3d::ShapeObj is modelled
    /// incompletely, so the exact element size is reconstructed here.
    struct Shape {
        const ResShape* mResShape;  // 0x00
        u8 _08[0x38 - 0x08];        // 0x08
        /// The bounding spheres of the shape, with two entries per LOD level. calcBounding_()
        /// stores the bounds of the first LOD level in the first entry.
        Sphere* mBoundSphereArray;  // 0x38
        u8 _40[0x68 - 0x40];        // 0x40
    };

    u8 _00[0x19];  // 0x00
    /// True while the model's shape block buffers are split per view.
    u8 mShapeBufferSplit;     // 0x19
    u8 _1a[0x30 - 0x1a];      // 0x1a
    u16 mNumShapes;           // 0x30
    u16 mNumMaterials;        // 0x32
    u8 _34[0x38 - 0x34];      // 0x34
    SkeletonObj* mSkeleton;   // 0x38
    Shape* mShapes;           // 0x40
    MaterialObj* mMaterials;  // 0x48
    Sphere* mBoundSphere;     // 0x50
};
KSYS_CHECK_SIZE_NX150(ModelObjView::Shape, 0x68);

}  // namespace nn::g3d
