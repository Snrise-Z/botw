#pragma once

#include "Game/Actor/actHorseRideInfo.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"

namespace uking::act {

/// Adjusts the rider's feet for the current mount and returns them to rest after dismounting.
class FootRotationRideInfo : public HorseRideInfo {
    SEAD_RTTI_OVERRIDE(FootRotationRideInfo, HorseRideInfo)

public:
    explicit FootRotationRideInfo(ksys::act::Actor* owner) : HorseRideInfo(owner) {}
    ~FootRotationRideInfo() override;

    void unbindBoneHandles() override;
    bool onRide(ksys::act::ActorLinkConstDataAccess* access) override;
    void onUnride() override;
    bool init() override;
    void stopRotation() override;
    void calc() override;

private:
    struct RotationHandle {
        enum class State : s32 {
            Riding,
            Returning,
        };

        void unbind();

        ksys::act::Actor* mOwner = nullptr;
        ksys::act::BoneHandle mBoneHandle;
        const sead::SafeString* mNodeName = nullptr;
        f32 mTargetAngle = 0.0f;
        const sead::Vector3f* mRotationAxis = nullptr;
        f32 mCurrentAngle = 0.0f;
        f32 mRotationRatio = 1.0f;
        f32 mReturnRotationRatio = 0.0f;
        State mState = State::Returning;
    };
    KSYS_CHECK_SIZE_NX150(RotationHandle, 0xd8);

    RotationHandle mRotationHandles[2];
    bool mFootRotationEnabled = false;
};
KSYS_CHECK_SIZE_NX150(FootRotationRideInfo, 0x1f0);

}  // namespace uking::act
