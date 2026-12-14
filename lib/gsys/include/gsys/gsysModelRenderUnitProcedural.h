#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnit.h"

namespace gsys {

/// A render unit whose drawing is driven procedurally by its owning IModelProcedural.
class ModelRenderUnitProcedural : public ModelRenderUnit {
public:
    // The member destructor is elided by the optimiser, so it is called explicitly to keep the
    // virtual pointer update the original destructor performs.
    ~ModelRenderUnitProcedural() override { mName.~SafeStringBase(); }

    int getType() const override;
    sead::SafeString getName() const override;
    bool isVisible() const override;
    bool resetShader(sead::Heap* heap) override;
    void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const override;

private:
    friend class IModelProcedural;

    sead::SafeString mName = "Proc(unnamed)";  // 0x20
    u32 mVisible = 1;                          // 0x30
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitProcedural, 0x38);

}  // namespace gsys
