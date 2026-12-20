#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonStateChangeRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonStateChangeRoot, ksys::act::ai::Ai)
public:
    explicit GanonStateChangeRoot(const InitArg& arg);
    ~GanonStateChangeRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the "壁に向かう" child, which walks towards the target. The destination is a
    /// point on the line from the actor to the target, one wall distance away.
    void changeToHeadToWallChild();
    /// Switches to the "壁張り付き" child, which clings to the wall next to the home position.
    void changeToClingToWallChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    /* 0x40 */ f32 mChangeTimer{};
};
KSYS_CHECK_SIZE_NX150(GanonStateChangeRoot, 0x48);

}  // namespace uking::ai
