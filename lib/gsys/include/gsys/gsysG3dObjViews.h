#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <nn/util/MathTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class MaterialObj;
class ResMaterial;
class ResMesh;
class ResModel;
class ResSkeleton;
class ShapeObj;
class SkeletonObj;
}  // namespace nn::g3d

namespace gsys {

/// View of the leading fields of an nn::g3d::ModelObj. The SDK's ModelObj keeps these members
/// private and exposes only a few accessors, so gsys reads them through this view.
struct ModelObjView {
    nn::g3d::ResModel* mResModel;       // 0x00
    u8 _08[0x8];                        // 0x08
    void* _10;                          // 0x10
    u8 _18;                             // 0x18
    u8 _19;                             // 0x19
    u16 _1a;                            // 0x1a
    u8 _1c[0x4];                        // 0x1c
    void* _20;                          // 0x20
    void* _28;                          // 0x28
    u16 mNumShapes;                     // 0x30
    u16 mNumMaterials;                  // 0x32
    nn::g3d::SkeletonObj* mSkeleton;    // 0x38
    nn::g3d::ShapeObj* mShapes;         // 0x40
    nn::g3d::MaterialObj* mMaterials;   // 0x48
    void* _50;                          // 0x50
    void* mUserData;                    // 0x58
    void* _60;                          // 0x60
    void* _68;                          // 0x68
    void* _70;                          // 0x70
    void* mBoneVisibilityCallback;      // 0x78
    void* mMaterialVisibilityCallback;  // 0x80
    bool _88;                           // 0x88
    int _8c;                            // 0x8c
};
KSYS_CHECK_SIZE_NX150(ModelObjView, 0x90);

/// View of an nn::g3d::SkeletonObj. The SDK only exposes GetRes(), so the matrix arrays and the
/// dirty flags are read through this view.
struct SkeletonObjView {
    nn::g3d::ResSkeleton* mRes;  // 0x00
    u16 mFlags;                  // 0x08
    u8 _0a[0xe];                 // 0x0a
    void* mLocalMtxArray;        // 0x18
    void* mWorldMtxArray;        // 0x20
};
KSYS_CHECK_SIZE_NX150(SkeletonObjView, 0x28);

/// View of one local matrix of an nn::g3d::SkeletonObj. The transform is stored as a translation
/// followed by a transposed 3x4 matrix.
struct SkeletonLocalMtx {
    u32 mFlags;                                         // 0x00
    u8 _04[0xc];                                        // 0x04
    sead::Vector3f mTranslation;                        // 0x10
    nn::util::neon::MatrixColumnMajor4x4fType mMatrix;  // 0x20
};
KSYS_CHECK_SIZE_NX150(SkeletonLocalMtx, 0x60);

/// View of one world matrix of an nn::g3d::SkeletonObj.
typedef nn::util::neon::MatrixColumnMajor4x4fType SkeletonWorldMtx;
KSYS_CHECK_SIZE_NX150(SkeletonWorldMtx, 0x40);

/// View of the leading fields of an nn::g3d::ShapeObj. The SDK only models a few members, so the
/// shape resource is read through this view.
struct ShapeObjView {
    nn::g3d::ResShape* mResShape;  // 0x00
};

/// View of the fields of an nn::g3d::MaterialObj used when reading or writing shader parameters.
/// The SDK's MaterialObj is opaque, so gsys reads it through this view.
struct MaterialObjView {
    const nn::g3d::ResMaterial* mResMaterial;  // 0x00
    u8 _08[0x8];                               // 0x08
    u32* mParamDirtyFlags;                     // 0x10
    u8 _18[0x14];                              // 0x18
    u8 mDirtyFlags;                            // 0x2c
    u8 _2d[0x1b];                              // 0x2d
    u8* mParamBuffer;                          // 0x48
    u8 _50[0x30];                              // 0x50
};
KSYS_CHECK_SIZE_NX150(MaterialObjView, 0x80);

/// View of the shader parameter table of an nn::g3d::ResMaterial.
struct ResShaderParamView {
    u8 _00[0x10];    // 0x00
    u8 mType;        // 0x10
    u8 _11;          // 0x11
    u16 mOffset;     // 0x12
    u32 mFlags;      // 0x14
    u16 mNextIndex;  // 0x18
    u8 _1a[0x6];     // 0x1a
};
KSYS_CHECK_SIZE_NX150(ResShaderParamView, 0x20);

/// View of the mesh data of an nn::g3d::ResShape.
struct ResMeshView {
    u8 _00[0x2c];       // 0x00
    u32 mIndexCount;    // 0x2c
    u32 mBaseVertex;    // 0x30
    u16 mSubMeshCount;  // 0x34
    u16 _36;            // 0x36
};
KSYS_CHECK_SIZE_NX150(ResMeshView, 0x38);

}  // namespace gsys
