#pragma once

#include "KingSystem/Sound/sndEquipNoiseBase.h"

namespace ksys::snd {

/// The quiver has a separate SLink asset for each arrow count range.
class EquipNoiseQuiver : public EquipNoiseBase {
public:
    EquipNoiseQuiver();
    ~EquipNoiseQuiver() override;

    void setArrowCount(s32 count);

private:
    bool bind_(const sead::SafeString& name) override;
    bool retryBind_() override;
    void emitFootstep_(const EquipNoiseSpeed& speed) override;
    void emit_(const EquipNoiseStrength& strength) override;
    void reset_() override;

    static const char* getArrowCountName(s32 index);
    void queueNoise(const xlink2::Locator* modifier, const sead::SafeString& name,
                    f32 delay_frames);

    static constexpr s32 NumArrowCountRanges = 3;
    /* 0x10 */ s32 mArrowCountRange{};
    /* 0x18 */ sead::FixedObjArray<EquipNoiseAsset, NumArrowCountRanges> mAssets;
};
KSYS_CHECK_SIZE_NX150(EquipNoiseQuiver, 0x98);

}  // namespace ksys::snd
