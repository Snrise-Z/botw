#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "gsys/gsysModelUnit.h"

namespace gsys {

class ModelRenderUnitProcedural;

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

    /// Builds the view/projection matrices used to draw the procedural unit.
    virtual void setupRenderPassViewProj(int view_index, void* view_proj) = 0;

private:
    s32 mViewNum;                             // 0xc8
    s32 _cc;                                  // 0xcc
    s32 mRenderUnitNum;                       // 0xd0
    s32 _d4;                                  // 0xd4
    ModelRenderUnitProcedural* mRenderUnits;  // 0xd8
};

}  // namespace gsys
