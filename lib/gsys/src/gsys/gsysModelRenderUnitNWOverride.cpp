#include "gsys/gsysModelRenderUnitNWOverride.h"

#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelProceduralShape.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderUnitNW.h"

namespace gsys {

ModelRenderUnitNWOverride::~ModelRenderUnitNWOverride() {
    // Keep the derived vtable installed while the base subobject is destroyed; the optimisation
    // barrier stops the compiler from dropping the store for an otherwise empty destructor.
    asm("");
}

sead::SafeString ModelRenderUnitNWOverride::getName() const {
    return mName;
}

bool ModelRenderUnitNWOverride::resetShader(sead::Heap* heap) {
    if (!ModelRenderUnitNW::resetShader(heap))
        return false;

    ModelProceduralShape::ResetArg arg{heap, this};
    mProceduralShape->mResetDelegate(arg);
    return true;
}

void ModelRenderUnitNWOverride::draw(ModelRenderCache* cache, int mesh_index, u32 pass) const {
    if (!cache->loadResource(this))
        return;

    ModelProceduralShape::Arg arg;
    arg.mCache = cache;

    // Pick the assignment the render unit's per-shape hint prefers for this shader assignment.
    G3dResShapeEx* shape = mShapeData;
    const u32 assign_type = cache->getShaderAssignType();
    const u32 hint = (mSubMeshPriorities[assign_type >> 3] >> ((assign_type & 7) * 2)) & 3;
    arg.mShaderProgram = &shape->getAssignInfo(assign_type * 4 + hint)->mShaderProgram;
    arg.mRenderUnit = this;
    arg.mMeshIndex = mesh_index;

    mProceduralShape->mDrawDelegate(arg);
}

}  // namespace gsys
