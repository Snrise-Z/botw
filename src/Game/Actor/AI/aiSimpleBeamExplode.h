#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::ai {

class SimpleBeamExplode : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleBeamExplode, ksys::act::ai::Ai)
public:
    explicit SimpleBeamExplode(const InitArg& arg);
    ~SimpleBeamExplode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Called when the "before impact" phase is over: either the beam travelled further than
    /// its maximum distance, or the child that was running during that phase has ended.
    virtual void onPreImpactEnd();

    void changeToPostProcess();
    /// Removes the attack body from the physics world and stops it.
    void removeRigidBodyFromWorld();

    // static_param at offset 0x38
    const float* mMaxDistance_s{};
    // static_param at offset 0x40
    const bool* mIsDelete_s{};
    /// The actor's main rigid body, driven by the beam's transform.
    ksys::phys::RigidBody* mMainBody{};  // 0x48
    /// The beam's attack sensor body.
    ksys::phys::RigidBody* mAtkBody{};  // 0x50
};
KSYS_CHECK_SIZE_NX150(SimpleBeamExplode, 0x58);

}  // namespace uking::ai
