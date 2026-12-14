#include "aal/CustomCurveXmlReader.h"

#include <cstddef>

#include <container/seadOffsetList.h>

namespace aal {

CustomCurveXmlReader::CustomCurveXmlReader(const sead::SafeString& name,
                                           const sead::SafeString& path, sead::Heap* heap)
    : mLoaded(false) {
    mSegments.initOffset(offsetof(CustomCurveSegment, mListNode));
    mLoaded = loadSettingByXml_(name, path, heap);
}

CustomCurveXmlReader::~CustomCurveXmlReader() {}

f32 CustomCurveXmlReader::getSegmentPos(s32 index) const {
    const CustomCurveSegment* segment = mSegments.nth(index);
    if (!segment)
        return 0.0f;

    return segment->mPos;
}

f32 CustomCurveXmlReader::getSegmentValue(s32 index) const {
    const CustomCurveSegment* segment = mSegments.nth(index);
    if (!segment)
        return 1.0f;

    return segment->mValue;
}

CustomCurveType CustomCurveXmlReader::getSegmentType(s32 index) const {
    const CustomCurveSegment* segment = mSegments.nth(index);
    if (!segment)
        return CustomCurveType();

    return segment->mType;
}

f32 CustomCurveXmlReader::getSegmentCoef(s32 index) const {
    const CustomCurveSegment* segment = mSegments.nth(index);
    if (!segment)
        return 1.0f;

    return segment->mCoef;
}

}  // namespace aal
