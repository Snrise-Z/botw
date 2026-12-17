#include "gsys/gsysModelRenderUnitNWArray.h"

#include <common/aglDisplayList.h>

#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysModelUnitDrawArray.h"

namespace gsys {

ModelRenderUnitNWArray::~ModelRenderUnitNWArray() {
    // Keep the derived vtable installed while the base subobject is destroyed; the optimisation
    // barrier stops the compiler from dropping the store for an otherwise empty destructor.
    asm("");
}

void ModelRenderUnitNWArray::draw(ModelRenderCache* cache, int mesh_index, u32 pass) const {
    ModelUnitDrawArray* draw_array = mModelUnit->getDrawArray();
    agl::DisplayList* display_list = mShapeData->getDisplayLists();

    u64 occlusion_bit = 0;
    if (cache->mRenderFlags & ModelRenderCache::Flag_LoadOcclusionQuery)
        occlusion_bit = cache->mOcclusionQuery != nullptr ? 4 : 0;
    u64 display_list_bit = 0;
    if (cache->mRenderFlags & ModelRenderCache::Flag_UseDisplayList)
        display_list_bit = display_list->isValid() ? 2 : 0;
    const u32 pass_flags = cache->mPassFlags;
    u64 index = display_list_bit | occlusion_bit;
    index |= !(pass_flags & 0x80);

    cache->loadOcclusionQuery(nullptr);

    (draw_array->*ModelUnitDrawArray::cDrawEachNodeFuncs[index])(
        cache, this, mesh_index, cache->mFlags != 0 ? cache->mFlags : 1);
}

}  // namespace gsys
