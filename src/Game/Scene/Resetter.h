#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class Resetter {
    Resetter() = default;
    SEAD_SINGLETON_DISPOSER(Resetter)

public:
    /// Phases of the reset state machine, in the order in which calc() runs them.
    enum class Phase : u32 {
        Idle = 0,
        ResetStart = 1,
        StoppingActorGeneration = 2,
        WaitingForActorGenerationStop = 3,
        DeletingActors = 4,
        WaitingForActorsDeleted = 5,
        WarpingPlayer = 6,
        SpecialProcessing = 7,
        StartingActorGeneration = 8,
        LoadingResources = 9,
        Resetting = 10,
        WaitingForProcessing = 11,
        PreparingFadeIn = 12,
        ReadyForFadeIn = 13,
    };

    void init();

    bool finishedReset();

    /// Starts a reset. @a actor_names is a comma-separated list of names of actors to delete in
    /// addition to the default set. @a reset_camera requests that the camera be reset to look at
    /// the player, and @a clear_gear_mgr_targets clears the gear manager's target list.
    bool startReset(s32 reset_type, s32 reset_option, const sead::SafeString& actor_names,
                    bool reset_camera, bool clear_gear_mgr_targets);

    /// Requests a warp reset to a position described by @a translate and @a rotate, using
    /// @a scale to scale the reset transform.
    bool requestWarpResetToPos(s32 reset_type, s32 reset_option, const sead::Vector3f& translate,
                               const sead::Vector3f& rotate, const sead::Vector3f& scale,
                               const sead::SafeString& actor_names, bool reset_camera);

    /// Requests a warp reset to the map position called @a pos_name.
    bool requestWarpResetToMapPosition(s32 reset_type, s32 reset_option,
                                       const sead::SafeString& pos_name,
                                       const sead::SafeString& actor_names, bool reset_camera);

    void calc();

private:
    Phase mPhase = Phase::Idle;  // 0x20
    s32 mResetType = 0;          // 0x24
    /// "ネタリセット[<phase>]": debug string that also names the camera look-at resource used in
    /// the resource load phase.
    sead::FixedSafeString<256> mPhaseName;  // 0x28
    /// Transform the player is warped to when mWarpPlayer is set.
    sead::Matrix34f mResetTransform;  // 0x140
    /// Whether the reset warps the player to mResetTransform.
    bool mWarpPlayer = false;  // 0x170
    /// Whether the camera should be reset to look at the player.
    bool mResetCamera = false;  // 0x171
    /// Whether the reset also clears the gear manager's target list.
    bool mClearGearMgrTargets = false;  // 0x172
    s32 mResetOption = 0;               // 0x174
    /// Comma-separated list of names of actors to delete in addition to the default set.
    sead::FixedSafeString<512> mActorNames;  // 0x178
};
KSYS_CHECK_SIZE_NX150(Resetter, 0x390);

}  // namespace uking
