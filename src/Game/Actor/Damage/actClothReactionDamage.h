#pragma once

#include "Game/Actor/Damage/actClothReactionSubUnit.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

class ClothReactionDamage : public ClothReactionSubUnit {
public:
    void deactivate() override;
    ~ClothReactionDamage() override;
    void resetBone() override;
    void calc() override;

private:
    /* 0x0e0 */ bool mReacting = false;
    /* 0x0e4 */ sead::Matrix34f mLocalImpactMtx = sead::Matrix34f::ident;
    /* 0x114 */ sead::Vector3f mLocalVelocity{0.0f, 0.0f, 0.0f};
    /* 0x120 */ sead::Vector3f mLocalAngularVelocity{0.0f, 0.0f, 0.0f};
    /* 0x12c */ ksys::Timer mTimer;
    /* 0x138 */ f32 mSpeed = 0.0f;
    /* 0x13c */ f32 mActiveTime = 0.0f;
    /* 0x140 */ sead::Vector3f mResetPos{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(ClothReactionDamage, 0x150);

}  // namespace uking::act
