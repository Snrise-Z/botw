#include <gsys/gsysModelViewInfo.h>

namespace gsys {

namespace {

/// Whether the level of detail is calculated from the view distance and the LOD scale instead of
/// from the LOD thresholds.
bool sEnableLodCalcSimple = false;

}  // namespace

ModelViewInfo::ModelViewInfo() {
    mLevel = -1;
    mFlag0 = 0;
    mFlag1 = 0;
    mValue = 1.0f;
    mValue2 = 0.0f;
    mData = &mFlag0;
}

ModelViewInfo::~ModelViewInfo() {}

// NON_MATCHING: the store of the level is duplicated into the early exits of the distance branch
// instead of being shared, the level 0 is rematerialised in each of those exits and the store of
// the threshold loop is placed after the loop; the computed values and the branches are
// identical.
void ModelViewInfo::calcLodLevel(int lod_num, const Lod& lod,
                                 const agl::cull::ViewFrustumCulling& culling,
                                 const sead::Sphere<sead::Vector3<float>>& bound, float distance) {
    if (mFlag1 & 1)
        return;

    // Another model unit's level of detail is shared with this view: clamp it to the number of
    // levels this view has.
    if (mData != &mFlag0) {
        const s32 level = *mData;
        const s32 max_level = lod_num - 1;
        mFlag0 = level < max_level ? level : max_level;
        return;
    }

    u8* const dst = mData;
    s32 level = 0;
    if (sEnableLodCalcSimple) {
        if (lod_num >= 2) {
            const f32 lod_distance = mValue2 + lod.mLodDistance0;
            if (lod_distance < distance) {
                const f32 scale = (distance - lod_distance) * lod.mLodScale;
                const f32 lod =
                    scale > 1.0f ? static_cast<f32>(lod_num - 1) : (lod_num - 2) * scale + 1.0f;
                level = static_cast<s32>(lod);
            }
        }
        *dst = level;
        return;
    }

    *dst = 0;
    for (s32 i = lod_num - 1; i >= 1; --i) {
        if (mValue < lod.mLodThresholds[i - 1]) {
            *dst = i;
            return;
        }
    }
}

// The function is empty in the original build: its address only contains a return instruction.
void ModelViewInfo::forceLodLevel(bool enable, int lod_level) {}

void ModelViewInfo::enableLodCalcSimple(bool enable) {
    sEnableLodCalcSimple = enable;
}

}  // namespace gsys
