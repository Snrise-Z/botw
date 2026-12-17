#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {

class MaterialObj;
class ShapeObj;
class SkeletonObj;
struct Sphere;

/// View of the object pointers that a g3d model object holds. The SDK's nn::g3d::ModelObj keeps
/// them private and exposes only a subset of them through accessors, so gsys reads the rest
/// through this view. The leading resource pointer is modelled by ModelObjResView.
struct ModelObjView {
    u8 _00[0x38];             // 0x00
    SkeletonObj* mSkeleton;   // 0x38
    ShapeObj* mShapes;        // 0x40
    MaterialObj* mMaterials;  // 0x48
    Sphere* mBoundSphere;     // 0x50
};

}  // namespace nn::g3d
