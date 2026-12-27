#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class RideableBase;
}

namespace uking::action {

class AnimalMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AnimalMoveBase, ksys::act::ai::Action)
public:
    explicit AnimalMoveBase(const InitArg& arg);
    ~AnimalMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual sead::Vector3f* getTargetPos();
    virtual bool isGoalReached(f32 distance);
    virtual bool isMoveDirClear(const sead::Vector3f& dir, f32 speed);
    virtual bool updateMoveToDir(act::RideableBase* rideable, s32 gear_type, s32 gear, s32 min_gear,
                                 const sead::Vector3f& dir);

    // static_param at offset 0x20
    const int* mMinUseGear_s{};
    // static_param at offset 0x28
    const int* mMaxUseGear_s{};
    // static_param at offset 0x30
    const int* mUseGearType_s{};
    // static_param at offset 0x38
    const int* mMinGearAtAutoGearDown_s{};
    // static_param at offset 0x40
    const float* mGoalDistanceTolerance_s{};
    // static_param at offset 0x48
    const bool* mCanUseHorseGearInput_s{};
    // static_param at offset 0x50
    const bool* mIsAutoGearDownEnabled_s{};
    // static_param at offset 0x58
    const bool* mHasToDecelerateNearGoal_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    /* 0x68 */ s32 mGear = 1;
};
KSYS_CHECK_SIZE_NX150(AnimalMoveBase, 0x70);

}  // namespace uking::action
