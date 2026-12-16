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
class ModelScene;

/// Callbacks invoked by the model manager while models and model scenes are created and removed.
class IModelMgrCallback {
public:
    virtual void onInitializeModelResource(ModelResource* resource);
    virtual void onAddModel(Model* model);
    virtual void onAddModelUnit(ModelUnit* unit);
    virtual void initMaterialShaderParamCallbacks(G3dResModelEx* model, s32 material_idx);
    virtual void onSetUpModelUnitMaterialAndShape(ModelUnit* unit, int material_idx,
                                                  sead::Heap* heap);
    virtual void onAddModelScene(ModelScene* scene);
    virtual void onRemoveModel(Model* model);
    virtual void callback7();
    virtual void callback8();
    virtual void callback9();
    virtual void onAddModelUnitNW(ModelUnit* unit, sead::Heap* heap);
    virtual void onRemoveModelUnitNW(ModelUnit* unit);
};

}  // namespace gsys
