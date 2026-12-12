#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalEnemyGrabShootOwnPart : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StalEnemyGrabShootOwnPart, ksys::act::ai::Ai)
public:
    explicit StalEnemyGrabShootOwnPart(const InitArg& arg);
    ~StalEnemyGrabShootOwnPart() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(StalEnemyGrabShootOwnPart, 0x40);

}  // namespace uking::ai
