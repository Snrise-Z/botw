#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>

namespace ksys::snd {

/// Occlusion controls used by the RemainsWater tag. Only borrow this object from EnvSePointMgr;
/// its layout and lifetime are not modeled here. Do not construct or delete it.
class WaterObjSound {
public:
    /// 0x7101037ed8: converts the center and full dimensions to an axis-aligned box.
    void setOcclusionBox(const sead::Vector3f& center, const sead::Vector3f& size);
    /// 0x7101037f5c: selects the faces used for sources outside the box.
    void setOcclusionFaceMask(u8 mask);
    /// 0x7101037f64: disabling the box also clears the cached occlusion levels.
    void setOcclusionEnabled(bool enabled);
};

}  // namespace ksys::snd
