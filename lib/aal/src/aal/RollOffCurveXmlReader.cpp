#include "aal/RollOffCurveXmlReader.h"

namespace aal {

RollOffCurveXmlReader::RollOffCurveXmlReader(const sead::SafeStringBase<char>& file_name,
                                             const sead::SafeStringBase<char>& label,
                                             sead::Heap* heap)
    : mLoaded(false), mRefDistance(1.0f), mMaxDistance(0.0f), mRollOffFactor(1.0f),
      mStartValue(1.0f), mIncreaseMode(false), mRollOffModel(RollOffModel::None) {
    mLoaded = loadSettingByXml_(file_name, label, heap);
}

RollOffCurveXmlReader::~RollOffCurveXmlReader() = default;

}  // namespace aal
