#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
template <typename T>
struct Sphere;
template <typename T>
struct Vector3;
}  // namespace sead

namespace agl::cull {
class ViewFrustumCulling;
}

namespace gsys {

/// Per-view information used when calculating a model unit's level of detail.
class ModelViewInfo {
public:
    /// Level of detail parameters shared by every view of a model unit.
    struct Lod {
        f32 mLodDistance0;      // 0x00
        f32 mLodDistance1;      // 0x04
        f32 mLodScale;          // 0x08
        f32 mLodThresholds[3];  // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(Lod, 0x18);

    ModelViewInfo();
    ~ModelViewInfo();

    /// Updates mFlag0 with the level of detail to use for the given distance.
    void calcLodLevel(int lod_num, const Lod& lod, const agl::cull::ViewFrustumCulling& culling,
                      const sead::Sphere<sead::Vector3<float>>& bound, float distance);
    static void forceLodLevel(bool enable, int lod_level);
    static void enableLodCalcSimple(bool enable);

    s32 mLevel;  // 0x00
    u8 _04[0x08 - 0x04];
    /// The byte the level of detail is taken from; points at mFlag0 unless the view shares the
    /// level of another model unit (see ModelUnit::setReferenceLod).
    u8* mData;  // 0x08
    u8 mFlag0;  // 0x10
    /// Bit 0: the level of detail must not be recalculated.
    u8 mFlag1;  // 0x11
    u8 _12[0x14 - 0x12];
    f32 mValue;   // 0x14
    f32 mValue2;  // 0x18
    u32 _1c;      // 0x1c
};
KSYS_CHECK_SIZE_NX150(ModelViewInfo, 0x20);

}  // namespace gsys
