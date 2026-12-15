#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAccessKey.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Drives the "aiming" effects of the Guardian/PriestBoss beam attacks: it plays the search,
/// locking and locked-on effects/sounds and fluctuates the beam's aim around a random offset.
class GuardianAimBeamState {
public:
    GuardianAimBeamState();
    ~GuardianAimBeamState();

    bool init(ksys::act::Actor* actor, const sead::SafeString& targetEffectName,
              const sead::SafeString& laserEffectName, const sead::SafeString& beamEffectName,
              const sead::SafeString& searchSoundName, const sead::SafeString& lockingSoundName,
              const sead::SafeString& lockedSoundName, f32 fluctuationRange, f32 fluctuationSpan,
              f32 fluctuationTime, f32 targetOffsetY, const sead::Vector3f& pos,
              const sead::SafeString& nodeName, const sead::Vector3f& nodeOffset);

    void update(const sead::Vector3f& pos);

    void end(const sead::SafeString& effectName);

    /// Sets how long the beam stays aimed at its target, in frames.
    void setAimTime(f32 aim_time) { mAimTime = aim_time; }
    /// Whether the aim time has elapsed, i.e. whether the beam has finished aiming.
    bool hasAimTimeElapsed() const { return mAimTime <= mTimer; }

private:
    ksys::act::Actor* mActor = nullptr;                          // 0x00
    sead::SafeString mLockedSoundName;                           // 0x08
    sead::SafeString mLockingSoundName;                          // 0x18
    xlink2::HandleELink mTargetEffect;                           // 0x28
    xlink2::HandleELink mLaserEffect;                            // 0x38
    xlink2::HandleELink mBeamEffect;                             // 0x48
    xlink2::HandleSLink mSearchSound;                            // 0x58
    xlink2::HandleSLink mLockingSound;                           // 0x68
    sead::Vector3f mFluctuationTargetPos{sead::Vector3f::zero};  // 0x78
    f32 mFluctuationRange = 0.0f;                                // 0x84
    sead::Vector3f mFluctuationOffset{sead::Vector3f::zero};     // 0x88
    f32 mFluctuationSpan = 0.0f;                                 // 0x94
    f32 mFluctuationTime = 0.0f;                                 // 0x98
    f32 mTargetOffsetY = 0.0f;                                   // 0x9c
    gsys::BoneAccessKeyEx mBoneKey;                              // 0xa0
    f32 mTimer = 0.0f;                                           // 0xd8
    sead::Vector3f mBeamPos{sead::Vector3f::zero};               // 0xdc
    sead::Vector3f mNodeOffset;                                  // 0xe8
    f32 mAimTime = 150.0f;                                       // 0xf4
};
KSYS_CHECK_SIZE_NX150(GuardianAimBeamState, 0xf8);

/// Fades out the beam effects and sounds held by @a state.
void fadeBeamXLinks(GuardianAimBeamState* state);

}  // namespace uking::act
