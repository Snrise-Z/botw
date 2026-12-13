#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SandwormNoticeSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormNoticeSound, ksys::act::ai::Ai)
public:
    explicit SandwormNoticeSound(const InitArg& arg);
    ~SandwormNoticeSound() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

private:
    void changeToMoveChild();
    void changeToAttackChild();
    void changeToLostSightChild();
    void updateNoiseTargetLinkWhileMoving();

protected:
    // static_param at offset 0x38
    const float* mRetryDist_s{};
    // static_param at offset 0x40
    const float* mTargetActorLockOnDist_s{};
    // static_param at offset 0x48
    const float* mTargetPosLockOnDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x60
    ksys::Timer mTimer{};
    // 0x6c
    bool mHasLockedOnPos{};
    // 0x6d
    bool mHasLockedOnTarget{};
    // 0x70
    sead::Vector3f mNoisePos;
    // 0x7c
    sead::Vector3f mNearestNoisePos;
    // 0x88
    sead::Vector3f mAttackPos;
    // 0x98
    ksys::act::BaseProcLink mNoticeLink;
};
KSYS_CHECK_SIZE_NX150(SandwormNoticeSound, 0xa8);

}  // namespace uking::ai
