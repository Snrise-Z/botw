#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class XmlDocument;
}  // namespace sead

namespace aal {

/// Base class for FX parameter setters. Only the layout is relevant here; the implementation
/// lives in the (currently undecompiled) aal library.
class FxParamSetter {
public:
    SEAD_RTTI_BASE(FxParamSetter)

    FxParamSetter();
    virtual ~FxParamSetter() = default;

    virtual void resetImpl_();
    virtual void setupByXmlDocument(sead::XmlDocument* doc);
    virtual void save();
    virtual void load();

    void reset();
    void resetModifiedFlag();
    bool isOnModifiedFlagBit(s32 bit) const;
    void setModifiedFlagBit_(s32 bit);

private:
    u32 mFlags;  // 0x08
};
static_assert(sizeof(FxParamSetter) == 0x10, "aal::FxParamSetter size mismatch");

}  // namespace aal
