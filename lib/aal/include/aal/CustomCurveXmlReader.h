#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "aal/CustomCurveSegment.h"
#include "aal/CustomCurveType.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Reads a CustomCurve from an XML file.
class CustomCurveXmlReader {
public:
    CustomCurveXmlReader(const sead::SafeString& name, const sead::SafeString& path,
                         sead::Heap* heap);
    virtual ~CustomCurveXmlReader();

    bool isLoaded() const { return mLoaded; }
    s32 getNumOfSegments() const { return mSegments.size(); }

    f32 getSegmentPos(s32 index) const;
    f32 getSegmentValue(s32 index) const;
    CustomCurveType getSegmentType(s32 index) const;
    f32 getSegmentCoef(s32 index) const;

protected:
    bool loadSettingByXml_(const sead::SafeString& name, const sead::SafeString& path,
                           sead::Heap* heap);

private:
    bool mLoaded;                                    // 0x08
    sead::OffsetList<CustomCurveSegment> mSegments;  // 0x10
};
KSYS_CHECK_SIZE_NX150(CustomCurveXmlReader, 0x28);

}  // namespace aal
