#pragma once

#include <basis/seadTypes.h>

namespace gsys {
class ModelRenderUnitNW;
}

namespace nn::g3d {

class MaterialObj;
class ResModel;
class ShapeObj;
class SkeletonObj;

/// The runtime model object of a g3d model.
///
/// The SDK ships an identical `nn::g3d` class under the same name, but it keeps the shape and
/// material arrays private and provides neither a shape accessor nor a friend declaration. gsys
/// needs those arrays to look up a render unit's shape and material objects, so this copy mirrors
/// the SDK layout exactly and only adds the friendship. It must be kept in sync with the SDK.
class ModelObj {
public:
    SkeletonObj* GetSkeleton() const { return m_Skeleton; }

    s32 GetNumShapes() const { return m_NumShapes; }

private:
    friend class ::gsys::ModelRenderUnitNW;

    struct InitializeArgument;

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    const ResModel* m_ResModel;
    u32* mShapeVisibility;
    u32* mMaterialVisibility;
    u8 _18;
    u8 _19;
    u16 _1a;
    void* _20;
    void* _28;
    u16 m_NumShapes;
    u16 m_NumMaterials;
    SkeletonObj* m_Skeleton;
    ShapeObj* m_Shapes;
    MaterialObj* m_Materials;
    void* _50;
    void* m_UserData;
    void* _60;
    void* _68;
    void* _70;
    void* _78;
    void* _80;
    bool _88;
    int _8c;
};

}  // namespace nn::g3d
