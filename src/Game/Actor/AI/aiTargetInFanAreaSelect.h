#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiTargetInAreaSelect.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetInFanAreaSelect : public TargetInAreaSelect {
    SEAD_RTTI_OVERRIDE(TargetInFanAreaSelect, TargetInAreaSelect)
public:
    explicit TargetInFanAreaSelect(const InitArg& arg);
    ~TargetInFanAreaSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isTargetInArea() const override;

protected:
    void addChildParams(ksys::act::ai::InlineParamPack* params) override;
    void addTargetPosToChildParams(ksys::act::ai::InlineParamPack* params) override;

    /// Writes the origin of the fan-shaped area to @a out.
    virtual void getAreaOrigin(sead::Vector3f* out) const;
    /// Writes the direction the fan-shaped area points in to @a out.
    virtual void getAreaDir(sead::Vector3f* out) const;

    // static_param at offset 0x40
    const float* mNearYMax_s{};
    // static_param at offset 0x48
    const float* mNearYMin_s{};
    // static_param at offset 0x50
    const float* mFarYMax_s{};
    // static_param at offset 0x58
    const float* mFarYMin_s{};
    // static_param at offset 0x60
    const float* mXZRange_s{};
    // static_param at offset 0x68
    const float* mAngle_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(TargetInFanAreaSelect, 0x78);

}  // namespace uking::ai
