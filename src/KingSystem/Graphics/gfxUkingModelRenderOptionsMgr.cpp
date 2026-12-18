#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"

#include <cstring>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelNW.h>
#include <gsys/gsysModelRenderData.h>
#include <gsys/gsysModelRenderUnit.h>
#include <gsys/gsysModelUnit.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/Graphics/gfxSystem.h"

namespace ksys::gfx {

// The other model managers' entry points are free functions in this repository because those
// manager classes are not decompiled yet. The first argument is the manager object.
void unregisterModelUnit1(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit2(void* mgr, gsys::ModelUnit* model_unit);
void unregisterModelUnit3(void* mgr, gsys::ModelUnit* model_unit);
void registerModelUnit1(void* mgr, gsys::ModelUnit* model_unit, sead::Heap* heap);
void registerModelUnit2(void* mgr, gsys::ModelUnit* model_unit, sead::Heap* heap);
void registerModelUnit3(void* mgr, gsys::ModelUnit* model_unit, sead::Heap* heap);

// Undecompiled helper.
void setupModelUnitRenderData(UkingModelRenderOptionsMgr* mgr, gsys::ModelUnit* unit);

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

void UkingModelRenderOptionsMgr::registerModel(gsys::Model* model) {
    for (s32 i = 0; i < model->getUnits().size(); ++i) {
        model->getUnits().unsafeAt(i)->mModelUnit->resetAttribute(
            gsys::ModelUnit::Attribute::LodCalculation);
    }
}

// NON_MATCHING: clang normalises the boolean argument before the tail call and allocates a
// different register; the loop and the call are otherwise identical.
void UkingModelRenderOptionsMgr::setUpModel(gsys::Model* model, bool flag) {
    for (s32 i = 0; i < model->getUnits().size(); ++i)
        setUpModel(model->getUnits().unsafeAt(i)->mModelUnit, flag);
}

// NON_MATCHING: the two branches of the boolean dispatch are tested with a bit test instead of
// an equality comparison and the unit pointer is reloaded after the calls; the effects are
// identical.
void UkingModelRenderOptionsMgr::setUpModel(gsys::ModelUnit* unit, bool flag) {
    switch (flag) {
    case false:
        unit->setFrustumCullingIndex(0x16);
        unit->enableRenderViewOption(static_cast<gsys::ModelEnum::RenderViewOption>(0), false, -1);
        unit->enableRenderOption(static_cast<gsys::ModelEnum::RenderOption>(2), false);

        for (s32 i = 0; i < unit->getShapeNum(); ++i) {
            gsys::ModelRenderUnit* render_unit = unit->getModelRenderUnit(i);
            render_unit->setPassPriority((render_unit->getPassPriority() & 0xc3ffffff) | 0x8000000);
        }
        break;
    case true:
        unit->setFrustumCullingIndex(0);

        for (s32 i = 0; i < unit->getShapeNum(); ++i) {
            gsys::ModelRenderUnit* render_unit = unit->getModelRenderUnit(i);
            render_unit->setPassPriority(render_unit->getPassPriority() & 0xc3ffffff);
        }
        break;
    }
}

// NON_MATCHING: the render data's fields are initialised in a different order and the array
// allocation is scheduled differently; the values stored are identical.
void UkingModelRenderOptionsMgr::onAddModelUnitNW(gsys::ModelUnit* unit, sead::Heap* heap) {
    auto* data = new (heap, 8) gsys::ModelRenderData;
    data->mRenderIndex = -1;
    data->mUserData2 = nullptr;
    data->mUserData3 = nullptr;
    data->mUserData0 = nullptr;
    data->mUserData1 = nullptr;
    data->mIndexCount = 0;
    data->mFlags = 0;
    data->mIndices = nullptr;
    data->mIndexData = nullptr;
    unit->setRenderData(data);

    if (unit->getMaterialNum() >= 1) {
        const s32 material_num = unit->getMaterialNum();
        if (material_num >= 1) {
            auto* indices = new (heap, 8, std::nothrow) u32[material_num];
            if (indices) {
                memset(indices, 0, material_num * sizeof(u32));
                data->mIndexCount = material_num;
                data->mIndices = indices;
            }
        }
    }

    setupModelUnitRenderData(this, unit);
    unit->enableRenderOption(static_cast<gsys::ModelEnum::RenderOption>(0x16), true);

    if (auto* mgr = System::instance()->getGrudgeRenderer())
        registerModelUnit1(mgr, unit, heap);
    if (auto* mgr = System::instance()->getFarModelCullMgr())
        registerModelUnit2(mgr, unit, heap);
    if (auto* mgr = System::instance()->getMapRenderer())
        registerModelUnit3(mgr, unit, heap);

    unit->setLodParameter(10000.0f, 1.0f, -1);

    const u32 random = sead::GlobalRandom::instance()->getU32();
    const f32 value = sead::BitUtil::bitCast<f32>((random >> 9) | 0x3f800000) - 1.0f;
    static_cast<gsys::ModelNW*>(unit)->setShapeInstanceValue(value);
}

}  // namespace ksys::gfx
