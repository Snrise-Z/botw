#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class Actor;
class ActorContactCollector;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

/// Installed on the belt actor's body hit list so contact points apply the conveyor velocity.
bool beltConveyorContactCallback(ksys::act::Actor* actor,
                                 ksys::act::ActorLinkConstDataAccess* accessor,
                                 ksys::phys::RigidBody* other_body, ksys::phys::RigidBody* body);

class BeltConveyor : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeltConveyor, ksys::act::ai::Action)
public:
    explicit BeltConveyor(const InitArg& arg);
    ~BeltConveyor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcConveyorVelocity();

    /// Direction the belt moves in, normalised and scaled by the rotation speed.
    /* 0x1c */ sead::Vector3f mBeltDir{0, 0, 0};
    /// The conveyor velocity applied to contacting bodies.
    /* 0x28 */ sead::Vector3f mVelocity{0, 0, 0};
    /// The belt's normal, normalised.
    /* 0x34 */ sead::Vector3f mBeltNormal{0, 0, 0};
    /// Height of the belt's top surface above the actor's origin, from the actor's AABB.
    /* 0x40 */ f32 mBeltHeight = 0.0f;
    // static_param at offset 0x48
    const float* mASRate_s{};
    // static_param at offset 0x50
    const bool* mIsReverse_s{};
    // static_param at offset 0x58
    sead::SafeString mASName_s{};
    // map_unit_param at offset 0x68
    const float* mRotateSpeed_m{};
};
KSYS_CHECK_SIZE_NX150(BeltConveyor, 0x70);

}  // namespace uking::action
