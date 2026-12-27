#pragma once

#include "Game/Actor/actFootRotationRideInfo.h"

namespace uking::act {

/// Also turns a mounted enemy's upper body towards a target direction.
class FootAndSpineRotationRideInfo : public FootRotationRideInfo {
    SEAD_RTTI_OVERRIDE(FootAndSpineRotationRideInfo, FootRotationRideInfo)

public:
    explicit FootAndSpineRotationRideInfo(ksys::act::Actor* owner) : FootRotationRideInfo(owner) {}
    ~FootAndSpineRotationRideInfo() override;

    void unbindBoneHandles() override;
    bool onRide(ksys::act::ActorLinkConstDataAccess* access) override;
    void onUnride() override;
    bool init() override;
    void stopRotation() override;
    void calc() override;

private:
    enum RideState : u16 {
        TurnSpineToTarget = 1 << 6,
        SpineRotationActive = 1 << 7,
    };

    ksys::act::BoneHandle mSpineHandle;
    sead::Vector3f mTargetDirection{0.0f, 0.0f, 0.0f};
    f32 mSpineAngle = 0.0f;
    f32 mSpineRotationRatio = 0.12f;
};
KSYS_CHECK_SIZE_NX150(FootAndSpineRotationRideInfo, 0x2b0);

}  // namespace uking::act
