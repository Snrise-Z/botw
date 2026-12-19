#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NPCRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCRoam, ksys::act::ai::Ai)
public:
    explicit NPCRoam(const InitArg& arg);
    ~NPCRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    void changeToMove();
    void changeToStandbyChild();

    // static_param at offset 0x38
    const int* mWaitFrame_s{};
    // static_param at offset 0x40
    const int* mWaitFrameRand_s{};
    // static_param at offset 0x48
    const float* mRadius_s{};
    // static_param at offset 0x50
    const float* mWalkDistMin_s{};
    // static_param at offset 0x58
    const float* mWalkDistMax_s{};
    // dynamic_param at offset 0x60
    sead::SafeString mWaitASName_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mBasisPos_d{};
    // 0x78
    sead::Vector3f mTargetPos;
    /// Name of the AS played by the move child; built from the wait AS name on enter.
    // 0x88
    sead::FixedSafeString<32> mMoveASKeyName{};
};
KSYS_CHECK_SIZE_NX150(NPCRoam, 0xc0);

}  // namespace uking::ai
