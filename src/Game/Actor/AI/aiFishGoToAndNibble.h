#pragma once

#include <math/seadBoundBox.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::ai {

class FishGoToAndNibble : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(FishGoToAndNibble, ksys::act::ai::Ai)
public:
    explicit FishGoToAndNibble(const InitArg& arg);
    ~FishGoToAndNibble() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    void changeToMarchEndChild();
    void changeToAdvanceChild();

    // static_param at offset 0x38
    const int* mNumTimeNibbleMin_s{};
    // static_param at offset 0x40
    const int* mNumTimeNibbleRand_s{};
    // static_param at offset 0x48
    const float* mDistStartNibble_s{};
    // static_param at offset 0x50
    const float* mDistBackward_s{};
    // static_param at offset 0x58
    const float* mDepthGiveUp_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x68
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x70
    sead::Vector3f mMarchStartPos{0.0f, 0.0f, 0.0f};
    // 0x7c
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // 0x88
    sead::BoundBox3f mTargetAabb;
    // 0xa0
    sead::BoundBox3f mSelfAabb;
    // 0xb8
    f32 mAdvanceDistance{};
    // 0xc0
    ksys::phys::RigidBody* mBody{};
    // 0xc8
    s8 mNibbleCount{};
};
KSYS_CHECK_SIZE_NX150(FishGoToAndNibble, 0xd0);

}  // namespace uking::ai
