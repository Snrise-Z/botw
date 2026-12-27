#pragma once

#include "Game/Actor/actLegIkBase.h"

namespace ksys::phys {
class FootIk;
class TwoBoneIk;
}  // namespace ksys::phys

namespace uking::act {

class GiantEnemyFootIk : public LegIkBase {
    SEAD_RTTI_OVERRIDE(GiantEnemyFootIk, LegIkBase)

public:
    GiantEnemyFootIk();
    ~GiantEnemyFootIk() override = default;
    bool hasGroundHit() const override;
    const sead::Vector3f& getFootPos() const override;
    const sead::SafeString& getBoneName() const override;
    bool init(sead::Heap* heap, const InitArg* arg) override;
    void finalize() override;
    void reset() override;
    void calc() override;

private:
    /* 0x14 */ sead::Vector3f mGroundPos = sead::Vector3f::zero;
    /* 0x20 */ sead::Vector3f mGroundNormal = sead::Vector3f::zero;
    /* 0x2c */ sead::Vector3f mSmoothedNormal = sead::Vector3f::ey;
    /* 0x38 */ ksys::phys::TwoBoneIk* mLegIk = nullptr;
    /* 0x40 */ ksys::phys::FootIk* mFootIk = nullptr;
    /* 0x48 */ bool mHasGroundHit = false;
    /* 0x4c */ f32 mAnkleOffsetY = 0.0f;
    /* 0x50 */ f32 mMaxFootHeight = 1000.0f;
    /* 0x54 */ f32 mFootRotationWeight;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyFootIk, 0x58);

}  // namespace uking::act
