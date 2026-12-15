#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnitNW.h"

namespace gsys {

/// A render unit that draws a cached model unit through the draw array of its model unit.
class ModelRenderUnitNWArray : public ModelRenderUnitNW {
public:
    ~ModelRenderUnitNWArray() override;

    void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const override;
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNWArray, 0x238);

}  // namespace gsys
