#include "gsys/gsysModelProceduralShape.h"

#include <new>

#include <prim/seadRuntimeTypeInfo.h>

#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelRenderUnitNWOverride.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

ModelProceduralShape::ModelProceduralShape() {}

ModelProceduralShape::~ModelProceduralShape() {}

// NON_MATCHING: the failed-initialisation path clears the render unit pointer with a conditional
// select instead of a branch, and the two pointer temporaries are allocated to swapped registers.
void ModelProceduralShape::overrideShapeDraw(ModelUnit* unit, int shape_index, sead::Heap* heap) {
    if (!sead::IsDerivedFrom<ModelNW>(unit))
        return;

    ModelNW* model = static_cast<ModelNW*>(unit);
    ModelNW::RenderUnitInitData init_data;
    init_data.mValid = false;

    ModelRenderUnitNWOverride* override = static_cast<ModelRenderUnitNWOverride*>(
        model->createRenderUnit_(shape_index, &init_data, sizeof(ModelRenderUnitNWOverride), heap));
    if (override) {
        new (override) ModelRenderUnitNWOverride;
        if (!model->initRenderUnit_(override, shape_index, init_data, heap))
            override = nullptr;
    }

    override->mProceduralShape = this;
    override->mName.format("%s(Proc)", override->getShapeData()->getName().cstr());
    override->resetShader(heap);
    unit->mShapeNum = 1000;
    unit->gatherVisibleModelRenderUnit();
}

}  // namespace gsys
