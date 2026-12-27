#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
class XmlDocument;
}  // namespace sead

namespace aal {

/// Tracks which effect parameters have changed since the last reset.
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
    void setupByResource(void* data, u32 size, sead::Heap* heap);

protected:
    void setModifiedFlagBit_(s32 bit);

private:
    sead::BitFlag32 mModifiedFlags;  // 0x08
};
static_assert(sizeof(FxParamSetter) == 0x10, "aal::FxParamSetter size mismatch");

}  // namespace aal
