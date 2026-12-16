#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace gsys {

class G3dResMaterialEx;
class ModelRenderState;
struct ModelResourceSetupArg;

/// The argument of IModelResourceCallback::onRenderStateUpdate.
struct ModelRenderStateUpdateArg {
    G3dResMaterialEx* mMaterial;     // 0x00
    ModelRenderState* mRenderState;  // 0x08
};

/// Interface for a subsystem that wants to be notified when a ModelResource is created or
/// destroyed.
class IModelResourceCallback {
public:
    /// Called right after the resource file has been set up, before the resource is populated.
    virtual void onCreate(const ModelResourceSetupArg& arg, sead::Heap* heap) = 0;
    /// Called before the resource file is cleaned up.
    virtual void onDestroy(const ModelResourceSetupArg& arg) = 0;
    /// XXX: Not decompiled yet; declared so that the vtable layout matches the original.
    virtual void m2_() {}
    /// Called once the render state of a material has been set up.
    virtual void onRenderStateUpdate(const ModelRenderStateUpdateArg& arg) = 0;
};

}  // namespace gsys
