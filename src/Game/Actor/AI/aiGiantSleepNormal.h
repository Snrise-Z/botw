#pragma once

#include <prim/seadDelegate.h>
#include "Game/Actor/AI/aiSleepNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::ai {

class GiantSleepNormal : public SleepNormal {
    SEAD_RTTI_OVERRIDE(GiantSleepNormal, SleepNormal)
public:
    explicit GiantSleepNormal(const InitArg& arg);
    ~GiantSleepNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToWakeUp() override;
    void changeToWait() override;
    bool shouldWakeUp() override;
    void setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source) override;

    /// Matches rigid bodies that belong to the player.
    class RigidBodyFilter
        : public sead::IDelegate2R<ksys::phys::RigidBody*, ksys::phys::RigidBody*, bool> {
    public:
        bool invoke(ksys::phys::RigidBody* body, ksys::phys::RigidBody* candidate) override;
    };

    enum class WakeReason : u32 { None, Notice, PlayerContact, Displaced, Damage };

    /* 0x60 */ const float* mForceAwakeDist_s{};
    /* 0x68 */ sead::SafeString mAwakeRbName_s{};
    /// Borrowed from the actor's Body set; absent if the body name cannot be resolved.
    /* 0x78 */ ksys::phys::RigidBody* mAwakeBody{};
    /* 0x80 */ sead::Vector3f mTargetPos;
    /* 0x8c */ sead::Vector3f mSleepPos;
    /* 0x98 */ WakeReason mWakeReason = WakeReason::None;
};
KSYS_CHECK_SIZE_NX150(GiantSleepNormal, 0xa0);

}  // namespace uking::ai
