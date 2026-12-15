#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelRenderCache;
class ModelRenderUnitNW;
class ModelShaderProgram;
class ModelUnit;

/// A helper that installs a procedurally driven render unit in place of the shapes of a ModelNW.
class ModelProceduralShape {
public:
    /// Carries the state of one draw of a procedural render unit to the draw callback.
    struct Arg {
        ModelRenderCache* mCache;              // 0x00
        const ModelRenderUnitNW* mRenderUnit;  // 0x08
        ModelShaderProgram* mShaderProgram;    // 0x10
        int mMeshIndex;                        // 0x18
    };

    /// Carries the render unit whose shader is about to be reset to the reset callback.
    struct ResetArg {
        sead::Heap* mHeap;                // 0x00
        ModelRenderUnitNW* mRenderUnit;   // 0x08
    };

    ModelProceduralShape();
    virtual ~ModelProceduralShape();

    /// Replaces the shape at @a shape_index of @a unit with a render unit that draws through this
    /// object's callbacks.
    void overrideShapeDraw(ModelUnit* unit, int shape_index, sead::Heap* heap);

private:
    friend class ModelRenderUnitNWOverride;

    sead::AnyDelegate1<const Arg&> mDrawDelegate;        // 0x08
    sead::AnyDelegate1<const ResetArg&> mResetDelegate;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelProceduralShape, 0x48);

}  // namespace gsys
