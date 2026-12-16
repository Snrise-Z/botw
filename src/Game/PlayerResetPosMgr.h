#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadSpinLock.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking {

/// Manages the positions the player is reset to (e.g. after falling out of the world) and runs the
/// state machine that resets the actors around the player.
class PlayerResetPosMgr {
    SEAD_SINGLETON_DISPOSER(PlayerResetPosMgr)

public:
    PlayerResetPosMgr() = default;

    /// A position the player can be reset to, and the yaw (in degrees) the player faces there.
    struct ResetPos {
        sead::Vector3f position;  // 0x00
        f32 angle;                // 0x0c
    };

    /// Step of the reset procedure; see PlayerResetPosMgr::calc() in the original code.
    enum class State : s32 {
        /// No reset is in progress.
        Idle = 0,
        /// Stops the frame interval override and discards the events that are pending.
        BeginReset = 1,
        /// Resets the game data flags that are restored when the player is reset.
        RequestGameDataReset = 2,
        /// Teleports the player to the reset position and prepares the camera state.
        MovePlayer = 3,
        /// The player was moved; GameScene::postCalc snaps the camera to it.
        MoveCamera = 4,
        /// Makes the player unequip its equipment.
        UnequipPlayer = 5,
        /// Stops actor generation and holds back the placement actors.
        StopActors = 6,
        /// Deletes the actors of the stage once the placement manager is idle.
        DeleteActors = 7,
        /// Waits until all actors have been deleted.
        WaitForActorsDeleted = 8,
        /// Restores actor generation and the UI, terrain and camera state.
        RestoreWorld = 9,
        /// Waits until the resources around the camera have been loaded.
        WaitForResources = 10,
        /// Waits until the stage generation is ready and has settled.
        WaitForStageGen = 11,
        /// Ends the reset procedure and restores the frame interval.
        Finish = 12,
    };

    /// @return whether no reset is in progress.
    bool isNotResetting() const;

    /// Runs one step of the reset procedure.
    void calc();

    /// Adds @a pos, with the yaw @a angle in degrees, to the list of reset positions.
    void addResetPos(const sead::Vector3f& pos, f32 angle);

    /// Stores the position and Y angle the player should be reset to, and records @a owner as
    /// the owner of the reset position.
    void setResetPos(const sead::Vector3f& pos, ksys::act::Actor* owner, f32 angle);

    /// Clears the stored reset position if it is owned by @a owner.
    void clearResetPosIfOwner(ksys::act::Actor* owner);

    /// Clears the overridden reset position if nobody owns it, and empties the list of positions.
    void clearResetPos();

private:
    /// Number of entries in mResetPositions that are in use.
    s32 mResetPosCount = 0;                             // 0x20
    sead::SafeArray<ResetPos, 0x40> mResetPositions{};  // 0x24

    /// Who set the overridden reset position, or null if nobody did.
    ksys::act::Actor* mResetPosOwner = nullptr;  // 0x428
    /// Whether mCurrentResetPos is in use.
    bool mHasCurrentResetPos = false;  // 0x430
    ResetPos mCurrentResetPos = {};    // 0x434

    sead::SpinLock mResetPosLock;  // 0x448
    State mState = State::Idle;    // 0x458
    sead::Vector3f _45c;           // 0x45c
    sead::Vector3f _468;           // 0x468
};
KSYS_CHECK_SIZE_NX150(PlayerResetPosMgr, 0x478);

}  // namespace uking
