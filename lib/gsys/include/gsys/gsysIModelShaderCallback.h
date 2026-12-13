#pragma once

namespace gsys {

/// Interface for objects that want to customise how a model's materials are set up.
/// The parameter types have not been decompiled yet, so only the vtable shape is modelled.
class IModelShaderCallback {
public:
    virtual void setupResMaterialShaderOption() {}
    virtual void setupResMaterial() {}
    virtual void setShaderVariationKey() {}
};

}  // namespace gsys
