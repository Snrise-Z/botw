#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"

#include <gsys/gsysModelRenderData.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/Graphics/gfxSystem.h"

namespace ksys::gfx {

// The managers' unregister entry points are free functions in this repository because the
// manager classes are not decompiled yet. The first argument is the manager.
void unregisterModelUnit1(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit2(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit3(void* mgr, gsys::ModelUnit* model_unit);

void UkingModelRenderOptionsMgr::destroyModelRenderData(gsys::ModelUnit* model_unit) {
    if (auto* mgr = System::instance()->getMapRenderer())
        unregisterModelUnit1(mgr, model_unit);

    if (auto* mgr = System::instance()->getFarModelCullMgr())
        unregisterModelUnit2(mgr, model_unit);

    if (auto* mgr = System::instance()->getGrudgeRenderer())
        unregisterModelUnit3(mgr, model_unit);

    gsys::ModelRenderData* data = model_unit->getRenderData();
    if (data) {
        if (data->mIndices)
            delete[] data->mIndices;
        delete data;
        model_unit->setRenderData(nullptr);
    }
}

}  // namespace ksys::gfx
