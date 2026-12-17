#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "Game/Actor/AI/aiRailMoveRemainsBGCamera.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class RemainsElectricBGCamera : public RailMoveRemainsBGCamera {
    SEAD_RTTI_OVERRIDE(RemainsElectricBGCamera, RailMoveRemainsBGCamera)
public:
    explicit RemainsElectricBGCamera(const InitArg& arg);
    ~RemainsElectricBGCamera() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    f32 getMoveSpeed() override;

protected:
    // static_param at offset 0x108
    sead::SafeString mParentActorName_s{};
    // 0x118
    ksys::act::BaseProcLink mParentActorLink{};
    // 0x128
    gsys::BoneAccessKeyEx mLeg1LKey{};
    // 0x160
    gsys::BoneAccessKeyEx mLeg1RKey{};
    // 0x198
    gsys::BoneAccessKeyEx mLeg2LKey{};
    // 0x1d0
    gsys::BoneAccessKeyEx mLeg2RKey{};
    // 0x208
    s32 mSearchRetryCount = 0;
};
KSYS_CHECK_SIZE_NX150(RemainsElectricBGCamera, 0x210);

}  // namespace uking::ai
