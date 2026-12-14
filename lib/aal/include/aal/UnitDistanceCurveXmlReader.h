#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Reads a UnitDistanceCurve from an XML file.
class UnitDistanceCurveXmlReader {
public:
    UnitDistanceCurveXmlReader(const sead::SafeString& name, const sead::SafeString& path,
                               sead::Heap* heap);
    virtual ~UnitDistanceCurveXmlReader();

protected:
    bool loadSettingByXml_(const sead::SafeString& name, const sead::SafeString& path,
                           sead::Heap* heap);

private:
    bool mLoaded;               // 0x08
    s32 mCurveType;             // 0x0c
    f32 mStartValue;            // 0x10
    f32 mEndValue;              // 0x14
    f32 mHoldDistance;          // 0x18
    f32 mUnitDistance;          // 0x1c
    f32 mDecayRatio;            // 0x20
    f32 mCullingStartDistance;  // 0x24
};
static_assert(sizeof(UnitDistanceCurveXmlReader) == 0x28,
              "aal::UnitDistanceCurveXmlReader size mismatch");

}  // namespace aal
