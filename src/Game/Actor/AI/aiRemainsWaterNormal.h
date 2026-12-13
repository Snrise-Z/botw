#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsWaterNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsWaterNormal, ksys::act::ai::Ai)
public:
    explicit RemainsWaterNormal(const InitArg& arg);
    ~RemainsWaterNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    // static_param at offset 0x38
    const sead::Vector3f* mInsideAreaWidth_s{};
    // static_param at offset 0x40
    const sead::Vector3f* mInsideAreaCenter_s{};
    // static_param at offset 0x48
    const sead::Vector3f* mInsideAreaWidth02_s{};
    // static_param at offset 0x50
    const sead::Vector3f* mInsideAreaCenter02_s{};
    // 0x58
    bool mIsFar{};
    // 0x5c
    sead::Vector3f mInsideAreaMin;
    // 0x68
    sead::Vector3f mInsideAreaMax;
    // 0x74
    sead::Vector3f mInsideArea02Min;
    // 0x80
    sead::Vector3f mInsideArea02Max;

    /// @return whether the player is inside either of the two inside-area boxes.
    bool isPlayerInAreaBoxes() const;
};

KSYS_CHECK_SIZE_NX150(RemainsWaterNormal, 0x90);

}  // namespace uking::ai
