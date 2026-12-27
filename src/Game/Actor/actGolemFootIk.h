#pragma once

#include "Game/Actor/actLegIkBase.h"

namespace uking::act {

class GolemFootIkSolver;

class GolemFootIk : public LegIkBase {
    SEAD_RTTI_OVERRIDE(GolemFootIk, LegIkBase)

public:
    GolemFootIk();
    ~GolemFootIk() override;
    bool hasGroundHit() const override;
    const sead::Vector3f& getFootPos() const override;
    const sead::SafeString& getBoneName() const override;
    bool init(sead::Heap* heap, const InitArg* arg) override;
    void finalize() override;
    void calc() override;
    void calcDisabled() override;
    virtual void addTipHeight(sead::Vector3f* target, const sead::Vector3f& tip);

private:
    /* 0x18 */ GolemFootIkSolver* mSolver = nullptr;
    /* 0x20 */ sead::Vector3f mGroundPos = sead::Vector3f::zero;
    /* 0x2c */ sead::Vector3f mFootPos = sead::Vector3f::zero;
    /* 0x38 */ bool mHasGroundHit = false;
    /* 0x3c */ f32 mRayLength = 3.0f;
};
KSYS_CHECK_SIZE_NX150(GolemFootIk, 0x40);

}  // namespace uking::act
