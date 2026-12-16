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
    /// Matches rigid bodies that belong to the player.
    class RigidBodyFilter
        : public sead::IDelegate2R<ksys::phys::RigidBody*, ksys::phys::RigidBody*, bool> {
    public:
        bool invoke(ksys::phys::RigidBody* body, ksys::phys::RigidBody* candidate) override;
    };

    // static_param at offset 0x60
    const float* mForceAwakeDist_s{};
    // static_param at offset 0x68
    sead::SafeString mAwakeRbName_s{};
};

}  // namespace uking::ai
