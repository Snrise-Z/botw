#pragma once

#include <math/seadBoundBox.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChmVolRateCheckBlankOk : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ChmVolRateCheckBlankOk, ksys::act::ai::Ai)
public:
    explicit ChmVolRateCheckBlankOk(const InitArg& arg);
    ~ChmVolRateCheckBlankOk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mVolTh_s{};
    // static_param at offset 0x40
    const float* mDebugScale_s{};
    // static_param at offset 0x48
    const bool* mDebugDraw_s{};
    // static_param at offset 0x50
    const bool* mIsInvalidBreakJudge_s{};
    // map_unit_param at offset 0x58
    const int* mFreezeTarget_m{};
    // map_unit_param at offset 0x60
    const float* mIceBreakScale_m{};

    // 0x68: bounding box of the referenced actor, offset by its position. Only written by this
    // class's decompiled methods.
    sead::BoundBox3f mRefAabb;
    // 0x80: counter reset when a reference is captured and set before switching to the "オン"
    // child.
    s32 mOnTimer{1};
    // 0x84: bounding box corners of the referenced actor, in this actor's local space.
    sead::Vector3f mCorners[8];
    // 0xe4: this actor's bounding box at the time the AI was entered.
    sead::Vector3f mMin;
    // 0xf0
    sead::Vector3f mMax;
    // 0xfc: volume of the referenced actor's bounding box.
    f32 mRefVolume{};
    // 0x100: volume of this actor's bounding box.
    f32 mVolume{};
    // 0x104: set once the referenced actor's bounding box could be read and transformed.
    bool mIsValid = true;
};
KSYS_CHECK_SIZE_NX150(ChmVolRateCheckBlankOk, 0x108);

}  // namespace uking::ai
