#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::behavior {

/// Controls the attack rigid body of an animal: it either enables it on enter or, when
/// "IsUseASEventAtCollision" is set, enables and disables it in response to the attack animation's
/// events.
class AnimalAttack : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AnimalAttack, ksys::act::ai::Behavior)
public:
    explicit AnimalAttack(const InitArg& arg);
    ~AnimalAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Enables or disables the attack body according to the attack animation's events.
    void updateAttackBodyByASEvent();

    // static_param
    /* 0x28 */ const bool* mIsUseASEventAtCollision{};
    // static_param
    /* 0x30 */ sead::SafeString mAtkRigidName;
    /* 0x40 */ bool mIsAttackBodyEnabled{};
    /// The first rigid body of the actor's "Body" group; toggled when the attack is active.
    /* 0x48 */ ksys::phys::RigidBody* mRigidBody{};
};
KSYS_CHECK_SIZE_NX150(AnimalAttack, 0x50);

}  // namespace uking::behavior
