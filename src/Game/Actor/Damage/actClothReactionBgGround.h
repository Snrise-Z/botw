#pragma once

#include "Game/Actor/Damage/actClothReactionSubUnit.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

/// A cloth reaction sub-unit that reacts to contact with the background (bg) ground.
class ClothReactionBgGround : public ClothReactionSubUnit {
public:
    void deactivate() override;
    ~ClothReactionBgGround() override;
    void resetBone() override;
    void calc() override;
    bool shouldSkipCalc() override;

private:
    ksys::phys::RigidBody* findBgSensorBody() const;
    bool getBgSensorGroundContact(sead::Vector3f* position, sead::Vector3f* normal);

    /* 0x0e0 */ sead::Vector3f mCurrentPos{0.0f, -1.0f, 0.0f};
    /* 0x0ec */ f32 mMoveSpeed = 10.0f;
    /* 0x0f0 */ bool mHasContact = false;
    /* 0x0f4 */ f32 mContactOffset = 0.0f;
    /* 0x0f8 */ bool mUseResetPos = false;
    /* 0x0fc */ sead::Vector3f mResetPos{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(ClothReactionBgGround, 0x108);

}  // namespace uking::act
