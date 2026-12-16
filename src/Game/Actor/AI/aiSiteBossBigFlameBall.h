#pragma once

#include "Game/Actor/AI/aiSiteBossFlameBall.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossBigFlameBall : public SiteBossFlameBall {
    SEAD_RTTI_OVERRIDE(SiteBossBigFlameBall, SiteBossFlameBall)
public:
    explicit SiteBossBigFlameBall(const InitArg& arg);
    ~SiteBossBigFlameBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcHold() override;
    bool handleMessage_(const ksys::Message& message) override;
    u32 getAttackType() override;
    /// A second virtual slot declared by this class: GanonFlameBall::getRotOffset is const, so
    /// this non-const overload is a distinct virtual, matching the original vtable's extra slot.
    virtual sead::Vector3f getRotOffset();

    // static_param at offset 0x1d0
    const sead::Vector3f* mDestOffset_s{};
    // static_param at offset 0x1d8
    const sead::Vector3f* mDestOffset1_s{};
    // map_unit_param at offset 0x1e0
    const float* mSpeed_m{};
    // map_unit_param at offset 0x1e8
    const sead::Vector3f* mRotOffset_m{};
    // 0x1f0, computed on enter and when the ball is possessed
    f32 mSpeed{};
    // 0x1f4, computed on enter
    sead::Vector3f mTransOffset;
    // 0x200, computed on enter and when the ball is possessed
    sead::Vector3f mDestOffset;
    // 0x20c, computed on enter and when the ball is possessed
    sead::Vector3f mRotOffset;
};
KSYS_CHECK_SIZE_NX150(SiteBossBigFlameBall, 0x218);

}  // namespace uking::ai
