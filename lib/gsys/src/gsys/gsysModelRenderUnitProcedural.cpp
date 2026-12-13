#include "gsys/gsysModelRenderUnitProcedural.h"

#include <heap/seadHeap.h>
#include "gsys/gsysIModelProcedural.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

// The member's destructor is elided by the optimiser, so it is called explicitly to keep the
// virtual pointer update the original destructor performs.
ModelRenderUnitProcedural::~ModelRenderUnitProcedural() {
    mName.~SafeStringBase();
}

int ModelRenderUnitProcedural::getType() const {
    return 2;
}

sead::SafeString ModelRenderUnitProcedural::getName() const {
    return mName;
}

bool ModelRenderUnitProcedural::isVisible() const {
    return (mVisible & 1) != 0;
}

bool ModelRenderUnitProcedural::resetShader(sead::Heap* heap) {
    return true;
}

void ModelRenderUnitProcedural::draw(ModelRenderCache* cache, int mesh_index, u32 pass) const {
    auto* unit = const_cast<IModelProcedural*>(static_cast<const IModelProcedural*>(mModelUnit));
    unit->setupRenderPassViewProj(mMaterialIndex, cache);
}

}  // namespace gsys
