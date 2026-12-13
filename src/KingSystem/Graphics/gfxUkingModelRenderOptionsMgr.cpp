#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"

#include <gsys/gsysModelRenderData.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/Graphics/gfxSystem.h"

namespace ksys::gfx {

// The managers below are not decompiled yet, so their members are reached through the offsets
// that the original uses and their entry points are declared as free functions (the generated
// code is identical: the manager is passed in the first argument register).
void unregisterModelUnit1(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit2(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit3(void* mgr, gsys::ModelUnit* model_unit);

void UkingModelRenderOptionsMgr::destroyModelRenderData(gsys::ModelUnit* model_unit) {
    auto* mgr1 = *reinterpret_cast<void**>(reinterpret_cast<u8*>(System::instance()) + 0x388);
    if (mgr1)
        unregisterModelUnit1(mgr1, model_unit);

    auto* mgr2 = *reinterpret_cast<void**>(reinterpret_cast<u8*>(System::instance()) + 0x3a8);
    if (mgr2)
        unregisterModelUnit2(mgr2, model_unit);

    auto* mgr3 = *reinterpret_cast<void**>(reinterpret_cast<u8*>(System::instance()) + 0x3a0);
    if (mgr3)
        unregisterModelUnit3(mgr3, model_unit);

    gsys::ModelRenderData* data = model_unit->getRenderData();
    if (data) {
        if (data->mIndices)
            delete[] data->mIndices;
        delete data;
        model_unit->setRenderData(nullptr);
    }
}

}  // namespace ksys::gfx
