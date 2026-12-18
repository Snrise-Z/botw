#pragma once

namespace gsys {

class G3dResMaterialEx;
class G3dResModelEx;

/// Interface for objects that want to customise how a model's materials are set up.
class IModelShaderCallback {
public:
    virtual void setupResMaterialShaderOption();
    virtual void setupResMaterial(G3dResModelEx* model, G3dResMaterialEx* material);
    virtual void setShaderVariationKey();

    /// The original implementation is a real (out-of-line) function, so declare it without a body.
    virtual void m3_();
};

}  // namespace gsys
