#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiSiteBossShootNormalArrowRoot.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Picks the bow child device the reflect arrows of a site boss are aimed at.
class SiteBossReflectArrowRoot : public SiteBossShootNormalArrowRoot {
    SEAD_RTTI_OVERRIDE(SiteBossReflectArrowRoot, SiteBossShootNormalArrowRoot)
public:
    explicit SiteBossReflectArrowRoot(const InitArg& arg);
    ~SiteBossReflectArrowRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    bool isHoldTimeOver() override;
    void onShootArrow() override;
    void changeToShootArrow() override;
    void getTargetPos(sead::Vector3f* pos) override;
    void getShootTargetPos(sead::Vector3f* pos) override;
    bool isAllArrowsShot() override;
    bool canContinueShooting() override;
    const sead::Vector3f* getArrowPosOffset() override;

    /// Returns the angle, in degrees, within which a child device counts as being in front of the
    /// boss and can therefore be picked as the target.
    virtual f32 getChildDeviceSearchAngle();

    /// Writes the position of the child device that is the current target to @a pos.
    /// @return whether the child device exists and is being calculated.
    bool getTargetChildDevicePos(sead::Vector3f* pos);

    /// Recomputes the distance from the boss to every child device that can still be picked.
    void updateChildDeviceDistances();

    // dynamic_param at offset 0x338
    bool* mIsReflectAmongChild_d{};
    // dynamic_param at offset 0x340
    ksys::act::BaseProcLink* mTargetActor_d{};
    /// A per-child-device array of procedure links. The constructor default-constructs it and the
    /// destructor destroys it, but no code in the binary reads or writes it, so it is not known
    /// what the AI stored here; it may well be a leftover.
    // 0x348
    sead::SafeArray<ksys::act::BaseProcLink, SiteBossChildActors::cNumChildDevices> _348;
    /// Whether the child device can no longer be picked. It is set on entry for the devices that
    /// have no actor or are not being calculated, and handleMessage_ sets it when a device reports
    /// that it broke or disappeared.
    // 0x488
    sead::SafeArray<bool, SiteBossChildActors::cNumChildDevices> mIsChildDeviceUnusable;
    /// Whether the child device has already been selected by the target search.
    // 0x49c
    sead::SafeArray<bool, SiteBossChildActors::cNumChildDevices> mIsChildDeviceSelected;
    /// Distance from the boss to the child device, or -1 if it cannot be picked.
    // 0x4b0
    sead::SafeArray<f32, SiteBossChildActors::cNumChildDevices> mChildDeviceDistances;
    /// The number of child devices that exist and are being calculated.
    // 0x500
    u32 mNumAvailableChildDevices{};
    /// The arrow index the target search was last performed for.
    // 0x504
    s32 mSearchedArrowIndex{-1};
    /// The index of the child device the arrows are currently aimed at, or -1 if there is none.
    // 0x508
    s32 mTargetChildDeviceIndex{-1};
    // The four bytes that remain up to the class size of 0x510 are tail padding; the derived
    // class places its own members there.
};
KSYS_CHECK_SIZE_NX150(SiteBossReflectArrowRoot, 0x510);

}  // namespace uking::ai
