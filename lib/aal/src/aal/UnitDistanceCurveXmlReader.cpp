#include "aal/UnitDistanceCurveXmlReader.h"

namespace aal {

UnitDistanceCurveXmlReader::UnitDistanceCurveXmlReader(const sead::SafeString& name,
                                                       const sead::SafeString& path,
                                                       sead::Heap* heap)
    : mLoaded(false), mCurveType(0), mStartValue(1.0f), mEndValue(0.0f), mHoldDistance(0.0f),
      mUnitDistance(1.0f), mDecayRatio(0.5f), mCullingStartDistance(0.0f) {
    mLoaded = loadSettingByXml_(name, path, heap);
}

UnitDistanceCurveXmlReader::~UnitDistanceCurveXmlReader() {}

}  // namespace aal
