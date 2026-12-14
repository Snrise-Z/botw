#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TurnAndLookToObjBase : public PlayerAction {
    SEAD_RTTI_OVERRIDE(TurnAndLookToObjBase, PlayerAction)
public:
    explicit TurnAndLookToObjBase(const InitArg& arg);
    ~TurnAndLookToObjBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Searches the actor's awareness sources for an actor whose name (and unique name, when
    /// specified) match. `link` and `pos` receive the closest matching target.
    virtual bool findLookAtTarget(ksys::act::BaseProcLink* link, sead::Vector3f* pos,
                                  const sead::SafeString& actor_name,
                                  const sead::SafeString& unique_name);

    /// Returns the position the actor should turn towards.
    virtual sead::Vector3f* getTurnTargetPos();

    // Look-at state owned by the base class; its own functions are not decompiled yet.
    /* 0x20 */ u8 _20[0x58];

    // dynamic_param at offset 0x78
    int* mObjectId_d{};
    // dynamic_param at offset 0x80
    int* mFaceId_d{};
    // dynamic_param at offset 0x88
    float* mTurnDirection_d{};
    // dynamic_param at offset 0x90
    bool* mIsValid_d{};
    // dynamic_param at offset 0x98
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0xa8
    sead::SafeString mUniqueName_d{};
    // dynamic_param at offset 0xb8
    sead::Vector3f* mPosOffset_d{};
    // dynamic_param at offset 0xc0
    sead::Vector3f* mTurnPosition_d{};
};

KSYS_CHECK_SIZE_NX150(TurnAndLookToObjBase, 0xc8);

}  // namespace uking::action
