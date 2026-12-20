#pragma once

#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

/// Root action of an area actor. It watches whether the player is inside the area: while the
/// player is inside it requests the configured camera pack and, when the "AutoSave" map unit
/// parameter is set, triggers an auto-save at the position of the linked
/// "ForceSetPosDirAutoSaveAnchor" map object. If both "WarpDestMapName" and "WarpDestPosName"
/// are set, the area also requests a change of scene to that destination.
class AreaRoot : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AreaRoot, ksys::act::ai::Action)
public:
    explicit AreaRoot(const InitArg& arg);
    ~AreaRoot() override;

    bool init_(sead::Heap* heap) override;
    void applyParams() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Whether the player is allowed to trigger another auto-save in this area.
    enum class AutoSaveState : u8 {
        /// The player has left the area; the auto-save waits for AutoSaveInterval frames.
        WaitingForInterval = 0,
        /// The player may trigger an auto-save while it is inside the area.
        Ready = 1,
        /// An auto-save was triggered; the player has to leave the area before another one.
        Saved = 2,
    };

    enum class Flag : u8 {
        /// Set on the first calc tick, which is skipped.
        CalcStarted = 1 << 0,
        /// Set while the "ForceSetPosDirAutoSaveAnchor" map object is found.
        HasSaveAnchor = 1 << 1,
    };

    // static_param at offset 0x20
    const float* mAutoSaveInterval_s{};
    // map_unit_param at offset 0x28
    const int* mCameraPriority_m{};
    // map_unit_param at offset 0x30
    const bool* mAutoSave_m{};
    // map_unit_param at offset 0x38
    const bool* mForceCalcInEvent_m{};
    // map_unit_param at offset 0x40
    sead::SafeString mCameraSet_m{};
    // map_unit_param at offset 0x50
    sead::SafeString mShape_m{};
    // map_unit_param at offset 0x60
    sead::SafeString mWarpDestMapName_m{};
    // map_unit_param at offset 0x70
    sead::SafeString mWarpDestPosName_m{};
    // 0x80
    /// Position of the auto-save anchor map object; written to the player save position flag.
    sead::Vector3f mSavePos = sead::Vector3f::zero;
    // 0x8c
    /// Rotation of the auto-save anchor map object; the Y angle is written to the save flag.
    sead::Vector3f mSaveRotate = sead::Vector3f::zero;
    // 0x98
    /// Frame counter value (as a float) at which the player was last seen leaving the area.
    f32 mLastAutoSaveFrame = 0;
    // 0x9c
    AutoSaveState mAutoSaveState = AutoSaveState::Ready;
    // 0x9d
    sead::TypedBitFlag<Flag> mFlags;
};
KSYS_CHECK_SIZE_NX150(AreaRoot, 0xa0);

}  // namespace uking::action
