#pragma once

namespace gsys {

/// Interface for objects that want to customise how a model's materials are set up.
class IModelShaderCallback {
public:
    virtual void setupResMaterialShaderOption();
    virtual void setupResMaterial();
    virtual void setShaderVariationKey();

    /// The original implementation is a real (out-of-line) function, so declare it without a body.
    virtual void m3_();
};

}  // namespace gsys
