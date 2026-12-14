#include "aal/ShapeTemplate.h"

#include "aal/ShapeParam.h"

namespace aal {

ShapeTemplate::ShapeTemplate()
    : mType(0), mVec1(sead::Vector3f::zero), mVec2(sead::Vector3f::zero),
      mVec3(sead::Vector3f::zero), mFlags(0), _8c(0x101), _8e(0) {}

ShapeTemplate::~ShapeTemplate() = default;

void ShapeTemplate::initialize(const sead::SafeStringBase<char>& name, const ShapeParam& param) {
    setObjName(name);

    mType = param.mType;
    mVec1 = param.mVec1;
    mVec2 = param.mVec2;
    mVec3 = param.mVec3;
    _8e = param.mFlag3;
    _8c = param.mFlagBits;
    mFlags = param.mFlags;
}

}  // namespace aal
