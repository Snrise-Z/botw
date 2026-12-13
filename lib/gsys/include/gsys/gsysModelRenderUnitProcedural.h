#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnit.h"

namespace gsys {

/// A render unit whose drawing is driven procedurally by its owning IModelProcedural.
class ModelRenderUnitProcedural : public ModelRenderUnit {
public:
    ~ModelRenderUnitProcedural() override;

    int getType() const override;
    sead::SafeString getName() const override;
    bool isVisible() const override;
    bool resetShader(sead::Heap* heap) override;
    void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const override;

private:
    sead::SafeString mName;  // 0x20
    u32 mVisible;            // 0x30
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitProcedural, 0x38);

}  // namespace gsys
