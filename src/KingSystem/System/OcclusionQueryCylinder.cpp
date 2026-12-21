#include "KingSystem/System/OcclusionQueryCylinder.h"

namespace ksys {

OcclusionQueryCylinder::OcclusionQueryCylinder() {
    mQueryIndex = 0;
    mQuery.mValidMask = 0xffff;
}

OcclusionQueryCylinder::~OcclusionQueryCylinder() = default;

void OcclusionQueryCylinder::init(sead::Heap* heap) {
    mQuery.initialize(heap);
}

}  // namespace ksys
