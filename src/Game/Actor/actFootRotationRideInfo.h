#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actHorseRideInfo.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Rotation information for an actor that is being ridden, such as the player on a horse.
///
/// Only the parts used by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
class FootRotationRideInfo : public HorseRideInfo {
    SEAD_RTTI_OVERRIDE(FootRotationRideInfo, HorseRideInfo)
public:
    explicit FootRotationRideInfo(ksys::act::Actor* owner) : HorseRideInfo(owner) {}
    ~FootRotationRideInfo() override;

    bool onRide(ksys::act::ActorLinkConstDataAccess* access) override;
    void onUnride() override;
    bool init() override;
    void stopRotation() override;
    void calc() override;

private:
    /// Per-foot handle that rotates a bone by an angle relative to a saved rotation.
    class RotationHandle {
    public:
        RotationHandle() = default;

    private:
        /* 0x00 */ ksys::act::Actor* mOwner = nullptr;
        /* 0x08 */ ksys::act::BoneHandle mBoneHandle;
        /* 0xb0 */ const void* _b0 = nullptr;
        /* 0xb8 */ f32 _b8 = 0.0f;
        /* 0xc0 */ const void* _c0 = nullptr;
        /* 0xc8 */ f32 _c8 = 0.0f;
        /* 0xcc */ f32 mAngle = 1.0f;
        /* 0xd0 */ f32 _d0 = 0.0f;
        /* 0xd4 */ s32 mState = 1;
    };

    RotationHandle mRotationHandles[2];  // 0x38, 0x110
    /* 0x1e8 */ u8 _1e8 = 0;
};
KSYS_CHECK_SIZE_NX150(FootRotationRideInfo, 0x1f0);

}  // namespace uking::act
