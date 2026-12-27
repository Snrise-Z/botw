#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/Action/actionSiteBossLswordAttack.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

class SiteBossLswordAtkWithChemical : public SiteBossLswordAttack {
    SEAD_RTTI_OVERRIDE(SiteBossLswordAtkWithChemical, SiteBossLswordAttack)
public:
    explicit SiteBossLswordAtkWithChemical(const InitArg& arg);
    ~SiteBossLswordAtkWithChemical() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void getAttackCenterPos(sead::Vector3f* pos);
    virtual f32 getEmitOffsetFromParent() const;
    virtual u32 getEmitStartIndex() const;

    // static_param at offset 0xe8
    const int* mEmitNum_s{};
    // static_param at offset 0xf0
    const int* mEmitInterval_s{};
    // static_param at offset 0xf8
    const int* mEmitAttackDamage_s{};
    // static_param at offset 0x100
    const int* mEmitActorMinDamage_s{};
    // static_param at offset 0x108
    const float* mEmitOffsetFromParent_s{};
    // static_param at offset 0x110
    const float* mEmitIntervalDist_s{};
    // static_param at offset 0x118
    const float* mEmitIntervalRotate_s{};
    // static_param at offset 0x120
    const float* mEmitScale_s{};
    // static_param at offset 0x128
    const float* mEmitMaxScale_s{};
    // static_param at offset 0x130
    const float* mScaleTime_s{};
    // static_param at offset 0x138
    const float* mEmitStartFrame_s{};
    // static_param at offset 0x140
    const float* mEmitAngleFromParent_s{};
    // static_param at offset 0x148
    const float* mEmitActorSpeedRotate_s{};
    // static_param at offset 0x150
    sead::SafeString mEmitActorName_s{};
    // static_param at offset 0x160
    sead::SafeString mEmitPartsName_s{};
    // static_param at offset 0x170
    sead::SafeString mCallSEKeyAtAtOn_s{};
    // static_param at offset 0x180
    const sead::Vector3f* mEmitActorSpeed_s{};

private:
    void sleepChemicalPartsAndFadeSLink();

    /* 0x188 */ bool mAttackStarted{};
    /* 0x189 */ bool mEmissionInterrupted{};
    /* 0x18a */ bool mAttackSEStarted{};
    /* 0x18c */ ksys::Timer mEmitTimer;
    /* 0x198 */ s32 mEmittedCount{};
    /* 0x1a0 */ ksys::phys::RigidBody* mBgSensor{};
    /* 0x1a8 */ sead::Buffer<bool> mGroundHits;
    /* 0x1b8 */ sead::Buffer<sead::Vector3f> mGroundPositions;
    /* 0x1c8 */ eft::Effect mAttackSE;
};
KSYS_CHECK_SIZE_NX150(SiteBossLswordAtkWithChemical, 0x1e8);

}  // namespace uking::action
