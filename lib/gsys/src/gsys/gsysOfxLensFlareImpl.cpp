#include "gsys/gsysOfxLensFlareImpl.h"

namespace gsys {

const agl::env::TypeInfo* OfxLensFlareImpl::sTypeInfo = nullptr;
const agl::env::TypeInfo* OfxLensFlareImpl::Preset::sTypeInfo = nullptr;

s32 OfxLensFlareImpl::Preset::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLensFlareImpl::Preset::getMaxElementNum() const {
    return 5;
}

OfxLensFlareImpl::~OfxLensFlareImpl() = default;

s32 OfxLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLensFlareImpl::getMaxElementNum() const {
    return 5;
}

}  // namespace gsys
