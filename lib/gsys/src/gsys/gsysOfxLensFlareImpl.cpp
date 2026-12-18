#include "gsys/gsysOfxLensFlareImpl.h"

namespace gsys {

OfxLensFlareImpl::~OfxLensFlareImpl() = default;

s32 OfxLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLensFlareImpl::getMaxElementNum() const {
    return 5;
}

}  // namespace gsys
