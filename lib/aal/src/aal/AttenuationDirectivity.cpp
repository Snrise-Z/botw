#include "aal/AttenuationDirectivity.h"

#include <math/seadMathCalcCommon.h>

#include "aal/AttenuationDirectivityReader.h"

namespace aal {

AttenuationDirectivity::AttenuationDirectivity(const sead::SafeStringBase<char>& name)
    : mInnerConeAngle(45.0f), mOuterConeAngle(90.0f), mOuterReduction(0.5f), mOuterFilter(0.5f),
      _68(0), _70(0) {
    setObjName(name);
}

AttenuationDirectivity::~AttenuationDirectivity() {}

void AttenuationDirectivity::setupFromResourceReader(const AttenuationDirectivityReader& reader) {
    if (!reader.isValid())
        return;

    const f32 inner = reader.getInnerConeAngle();
    if (inner >= 0.0f && inner <= 180.0f)
        mInnerConeAngle = inner;

    const f32 outer = reader.getOuterConeAngle();
    if (outer >= 0.0f && outer <= 180.0f)
        mOuterConeAngle = outer;

    const f32 reduction = reader.getOuterReduction();
    if (reduction >= 0.0f && reduction <= 1.0f)
        mOuterReduction = reduction;

    const f32 filter = reader.getOuterFilter();
    if (filter >= 0.0f && filter <= 1.0f)
        mOuterFilter = filter;
}

f32 AttenuationDirectivity::calcConeReduction(f32 param) const {
    if (param <= 0.0f)
        return 1.0f;

    if (param >= 1.0f)
        return mOuterReduction;

    return 1.0f - (1.0f - mOuterReduction) * param;
}

f32 AttenuationDirectivity::calcConeFilter(f32 param) const {
    if (param <= 0.0f)
        return 0.0f;

    if (param >= 1.0f)
        return mOuterFilter;

    return mOuterFilter * param;
}

f32 AttenuationDirectivity::getInnerConeAngleRad() const {
    return sead::Mathf::deg2rad(mInnerConeAngle);
}

f32 AttenuationDirectivity::getOuterConeAngleRad() const {
    return sead::Mathf::deg2rad(mOuterConeAngle);
}

}  // namespace aal
