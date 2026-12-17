#pragma once

#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class BaseProcAccessor;

class PhysicsUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(PhysicsUserTag, phys::UserTag)

public:
    explicit PhysicsUserTag(Actor* actor);
    ~PhysicsUserTag() override;

    Actor* getActor(BaseProcAccessor* accessor, Actor* other_actor) const;
    bool acquireActor(BaseProcAccessor* accessor) const;

    Actor* getActor() const { return mActor; }

    void onMaxPositionExceeded(phys::RigidBody* body) override;
    void onImpulse(phys::RigidBody* body_a, phys::RigidBody* body_b, float impulse_a) override;
    void onBodyShapeChanged(phys::RigidBody* body) override;
    void onWaterContact(phys::RigidBody* body) override;
    const sead::SafeString& getName() const override;
    void onInvalidParameter(phys::RigidBody* rigid_body, int code) override;
    const sead::SafeString& getName(phys::RigidBody* rigid_body) const override;

private:
    /* 0x08 */ Actor* mActor = nullptr;
    /* 0x10 */ int _10 = -1;
    /* 0x14 */ u16 _14 = 0;
};
KSYS_CHECK_SIZE_NX150(PhysicsUserTag, 0x18);

}  // namespace ksys::act
