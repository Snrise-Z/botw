#include "KingSystem/Graphics/aglDepthShadow.h"

#include "KingSystem/Utils/Types.h"

namespace agl::sdw {

KSYS_CHECK_SIZE_NX150(DepthShadowUnit, 0x5d8);

using BitFlag = sead::BitFlag<u32>;
using BoundBox = sead::BoundBox3f;
using Sphere = sead::Sphere<sead::Vector3f>;

template BitFlag DepthShadow::checkAndUpdateLightSpaceDirectional_(const BoundBox&, int, BitFlag);
template BitFlag DepthShadow::checkAndUpdateLightSpaceDirectional_(const Sphere&, int, BitFlag);
template BitFlag DepthShadow::checkAndUpdateLightSpace_(const BoundBox&, int, BitFlag);
template BitFlag DepthShadow::checkAndUpdateLightSpace_(const Sphere&, int, BitFlag);
template BitFlag DepthShadow::checkOnly_(const BoundBox&, int, BitFlag);
template BitFlag DepthShadow::checkOnly_(const Sphere&, int, BitFlag);
template BitFlag DepthShadow::noCheck_(const BoundBox&, int, BitFlag);
template BitFlag DepthShadow::noCheck_(const Sphere&, int, BitFlag);

template bool DepthShadowUnit::isInsideClipPlanes_(const BoundBox&) const;
template bool DepthShadowUnit::isInsideClipPlanes_(const Sphere&) const;

}  // namespace agl::sdw
