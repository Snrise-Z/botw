#include "gsys/gsysOfxLargeLensFlareImpl.h"

namespace gsys {

OfxLargeLensFlareImpl::~OfxLargeLensFlareImpl() = default;

s32 OfxLargeLensFlareImpl::getTypeID() const {
    return sTypeInfo->id;
}

s32 OfxLargeLensFlareImpl::getMaxElementNum() const {
    return 20;
}

}  // namespace gsys
