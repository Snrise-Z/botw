#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::ai {

class GuardianBeam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianBeam, ksys::act::ai::Ai)
public:
    explicit GuardianBeam(const InitArg& arg);
    ~GuardianBeam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    /// Ignites the chemical, stops the beam's bodies and changes to the "爆発" child.
    void changeToExplosion();

    // static_param at offset 0x38
    const float* mMaxDistance_s{};
    /// The actor's main rigid body, driven by the beam's transform.
    ksys::phys::RigidBody* mMainBody{};  // 0x40
    /// The beam's attack sensor body.
    ksys::phys::RigidBody* mAtkBody{};  // 0x48
};
KSYS_CHECK_SIZE_NX150(GuardianBeam, 0x50);

}  // namespace uking::ai
