#include "gsys/gsysOfxLensFlareRig.h"

namespace gsys {

OfxLensFlareImpl::~OfxLensFlareImpl() = default;

s32 OfxLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLensFlareImpl::getMaxElementNum() const {
    return 5;
}

OfxLargeLensFlareImpl::~OfxLargeLensFlareImpl() = default;

s32 OfxLargeLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLargeLensFlareImpl::getMaxElementNum() const {
    return 20;
}

}  // namespace gsys
