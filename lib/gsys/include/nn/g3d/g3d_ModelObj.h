#pragma once

#include <basis/seadTypes.h>

#include "nn/g3d/MaterialObj.h"
#include "nn/g3d/ShapeObj.h"

namespace gsys {
class ModelRenderUnitNW;
}

namespace nn::g3d {

class ResModel;
class SkeletonObj;

/// The runtime model object of a g3d model.
class ModelObj {
public:
    SkeletonObj* GetSkeleton() const { return m_Skeleton; }

    s32 GetNumShapes() const { return m_NumShapes; }

    ShapeObj* GetShapeObj(int index) const { return &m_Shapes[index]; }
    MaterialObj* GetMaterialObj(int index) const { return &m_Materials[index]; }

    s32 get_8c() const { return _8c; }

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
