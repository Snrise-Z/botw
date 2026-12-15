#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelProceduralShape.h"
#include "gsys/gsysModelRenderUnitNW.h"

namespace gsys {

/// A render unit installed by ModelProceduralShape::overrideShapeDraw whose drawing and shader
/// reset are forwarded to the owning procedural shape.
class ModelRenderUnitNWOverride : public ModelRenderUnitNW {
public:
    ~ModelRenderUnitNWOverride() override;

    sead::SafeString getName() const override;
    bool resetShader(sead::Heap* heap) override;

    void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const override;

private:
    friend class ModelProceduralShape;

    ModelProceduralShape* mProceduralShape = nullptr;  // 0x238
    sead::FixedSafeString<64> mName;                   // 0x240
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNWOverride, 0x298);

}  // namespace gsys
