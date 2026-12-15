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

    /// Copies the dynamic parameters into the look-at state.
    virtual void initLookAtParams();

    /// Searches the actor manager's procs for an actor whose name (and unique name, when
    /// specified) match, acquiring a matching target into @a link and writing its position to
    /// @a pos.
    virtual bool findLookAtTarget(ksys::act::BaseProcLink* link, sead::Vector3f* pos,
                                  const sead::SafeString& actor_name,
                                  const sead::SafeString& unique_name);

    /// Looks up the actor linked to this actor under @a actor_name, acquiring it into @a link
    /// and writing its position to @a pos.
    virtual bool findLinkedLookAtTarget(ksys::act::BaseProcLink* link, sead::Vector3f* pos,
                                        const sead::SafeString& actor_name);

    /// Fills mTargetDir with the direction towards the target selected by mObjectId, using
    /// @a link / @a dir as the source of the target.
    virtual void calcLookAtTargetDir(ksys::act::BaseProcLink* link, const sead::Vector3f* dir);

    /// Hands the computed direction to the character controller (no-op in this class).
    virtual void applyLookAt(ksys::act::BaseProcLink* link, const sead::Vector3f* pos);

    /// Applies the look-at to this actor's linked proc (no-op in this class).
    virtual void applyLookAtToLinkedProc();

    /// Returns the position the actor should turn towards.
    virtual sead::Vector3f* getTurnTargetPos();

    // The default look-at position used when the target is a fixed point in front of the actor.
    /* 0x20 */ sead::Vector3f mLookAtPos{0.0f, 1.5f, 100.0f};
    /// Absolute yaw difference (in degrees) used by the turn update to decide how the actor is
    /// rotated towards the target.
    /* 0x2c */ f32 mYawDiffThreshold = 3.0f;
    /* 0x30 */ int mObjectId = 0;
    /* 0x34 */ int mFaceId = 0;
    /* 0x38 */ sead::Vector3f mTargetDir = sead::Vector3f::zero;
    /// When set, the target's position from two frames ago is used instead of its current one.
    /* 0x44 */ bool mUsePreviousPos = false;
    /* 0x45 */ bool mIsValid = false;
    /* 0x48 */ sead::SafeString mActorName;
    /* 0x58 */ sead::SafeString mUniqueName;
    /// mPosOffset_d rotated into the target's frame by calcLookAtTargetDir.
    /* 0x68 */ sead::Vector3f mPosOffsetRotated = sead::Vector3f::zero;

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
