#pragma once

#include "Game/Actor/Action/actionSiteBossLswordAtkWithChemical.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SiteBossLswordWhirlSlash : public SiteBossLswordAtkWithChemical {
    SEAD_RTTI_OVERRIDE(SiteBossLswordWhirlSlash, SiteBossLswordAtkWithChemical)
public:
    explicit SiteBossLswordWhirlSlash(const InitArg& arg);
    ~SiteBossLswordWhirlSlash() override;

    void loadParams_() override;

protected:
    void calc_() override;
    s32 getAttackAttr() override;
    void getAttackCenterPos(sead::Vector3f* pos) override;
    f32 getEmitOffsetFromParent() const override;
    u32 getEmitStartIndex() const override;

    // static_param at offset 0x1e8
    const float* mEmitChangeDist_s{};
    // static_param at offset 0x1f0
    const float* mCircleEmitOffset_s{};

    /* 0x1f8 */ bool mUsingRailPoint{};
};
KSYS_CHECK_SIZE_NX150(SiteBossLswordWhirlSlash, 0x200);

}  // namespace uking::action
