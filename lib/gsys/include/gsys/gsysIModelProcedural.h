#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "gsys/gsysModelRenderUnitProcedural.h"
#include "gsys/gsysModelUnit.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelRenderCache;

/// Interface for procedurally drawn model units (e.g. the sky and terrain).
class IModelProcedural : public ModelUnit {
    SEAD_RTTI_OVERRIDE(IModelProcedural, ModelUnit)
public:
    IModelProcedural();
    ~IModelProcedural() override;

    sead::SafeString getName() const override;
    int getMaterialNum() const override;
    void setMaterialVisible(int material_idx, bool visible) override;
    bool isMaterialVisible(int material_idx) const override;
    int getShapeNum() const override;
    ModelRenderUnit* getModelRenderUnit(int idx) override;
    const ModelRenderUnit* getModelRenderUnit(int idx) const override;
    int getViewNum() const override;

    /// Creates the render units and prepares the procedural unit for drawing.
    void initializeModelProcedural(int render_unit_num, int view_num, sead::Heap* heap);
    /// Renames the render unit at @a index; the name is used by the render pass callback.
    void setProcedualPassName(int index, const sead::SafeStringBase<char>& name);
    /// Sets the sort priorities of the render unit at @a index.
    void setProcedualPassPriority(int index, int priority_a, int priority_b);

    /// Draws the particle pass with the given material index.
    virtual void drawProcedural(int index, ModelRenderCache* cache) = 0;

private:
    /// Returns the render unit at @a index, or the first one if @a index is out of range.
    ModelRenderUnitProcedural* getRenderUnit(int index) {
        return static_cast<u32>(index) < mRenderUnitNum ? &mRenderUnits[index] : mRenderUnits;
    }

    const ModelRenderUnitProcedural* getRenderUnit(int index) const {
        return static_cast<u32>(index) < mRenderUnitNum ? &mRenderUnits[index] : mRenderUnits;
    }

    s32 mViewNum;                             // 0xc8
    s32 _cc;                                  // 0xcc
    u32 mRenderUnitNum;                       // 0xd0
    s32 _d4;                                  // 0xd4
    ModelRenderUnitProcedural* mRenderUnits;  // 0xd8
};
KSYS_CHECK_SIZE_NX150(IModelProcedural, 0xe0);

}  // namespace gsys
