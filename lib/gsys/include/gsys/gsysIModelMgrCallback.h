#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace gsys {

class G3dResModelEx;
class Model;
class ModelResource;
class ModelUnit;
class ModelUnitDrawArray;
class ModelScene;

/// Callbacks invoked by the model manager while models and model scenes are created and removed.
class IModelMgrCallback {
public:
    virtual void onInitializeModelResource(ModelResource* resource);
    virtual void onAddModel(Model* model, sead::Heap* heap);
    virtual void onAddModelUnit(ModelUnit* unit);
    virtual void initMaterialShaderParamCallbacks(G3dResModelEx* model, s32 material_idx,
                                                  sead::Heap* heap);
    virtual void onSetUpModelUnitMaterialAndShape(ModelUnit* unit, int material_idx,
                                                  sead::Heap* heap);
    virtual void onAddModelScene(ModelScene* scene, sead::Heap* heap);
    virtual void onRemoveModel(Model* model);
    virtual void callback7();
    virtual void callback8();
    /// Called when a model unit's draw array has been created.
    virtual void onAddModelUnitDrawArray(ModelUnit* unit, ModelUnitDrawArray* draw_array,
                                         sead::Heap* heap);
    virtual void onAddModelUnitNW(ModelUnit* unit, sead::Heap* heap);
    virtual void onRemoveModelUnitNW(ModelUnit* unit);
};

}  // namespace gsys
