#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionTeleportBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LandTeleport : public TeleportBase {
    SEAD_RTTI_OVERRIDE(LandTeleport, TeleportBase)
public:
    explicit LandTeleport(const InitArg& arg);
    ~LandTeleport() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    sead::Vector3f* getTeleportPos() override;
    void updateTeleportPos() override;
    /// Computes the random offset added to the teleport position in mTeleportOffset.
    virtual void calcTeleportOffset();
    /// Returns whether the teleport position lies inside an auto placement avoidance area.
    virtual bool canTeleportToPos();

protected:
    void calc_() override;

    // static_param at offset 0x78
    const float* mDistXZ_s{};
    // static_param at offset 0x80
    const float* mDistY_s{};
    // static_param at offset 0x88
    const float* mSearchClosestPointRadius_s{};
    // static_param at offset 0x90
    const bool* mIsNormalizeAxisY_s{};
    // 0x98: destination the actor is teleported to, computed by updateTeleportPos()
    sead::Vector3f mTeleportPos{};
    // 0xa4: random offset added to the target position by calcTeleportOffset()
    sead::Vector3f mTeleportOffset{};
    // 0xb0: actor position saved on enter, used as the reference for the validity checks
    sead::Vector3f mCurrentPos{};
};

/// Returns whether @a pos is inside one of the areas that auto placement must avoid. @a action is
/// unused by the original implementation.
/// The body (0x71001cdf68) has not been decompiled yet; only its signature is known.
bool isNonAutoPlacementPos(ksys::act::ai::ActionBase* action, const sead::Vector3f* pos);

}  // namespace uking::action
