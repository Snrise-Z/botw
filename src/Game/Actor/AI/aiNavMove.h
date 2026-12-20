#pragma once

#include <container/seadObjList.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class NavSearchControl;
}

namespace uking::ai {

/// Base AI that moves the actor towards a target position using the nav mesh.
class NavMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavMove, ksys::act::ai::Ai)
public:
    explicit NavMove(const InitArg& arg);
    ~NavMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

    /// Candidate target positions.
    using TargetPosList = sead::FixedObjList<sead::Vector3f, 8>;

protected:
    void calc_() override;

    /// Sets up the nav mesh query of the actor's nav mesh character.
    virtual bool initNavMeshQueryMaybe();
    /// Makes the "移動" child move towards @a pos.
    virtual void changeToMove(const sead::Vector3f& pos);
    /// Collects the positions the AI may move to. Does nothing by default.
    virtual void collectTargetPosCandidates(TargetPosList& candidates) {}
    /// Searches for a target position and starts moving towards it.
    /// The body (0x71004b6884) has not been implemented yet: it copies the candidate positions
    /// with sead::ObjList's copy routine (0x710038520c), which is not declared in our sead
    /// headers yet.
    virtual void searchTargetPos();
    /// Called when the current target could not be used. Does nothing by default.
    virtual void updateTarget() {}
    /// Called when the child that was moving has finished moving.
    virtual void onMoveFinished() { setFinished(); }
    /// Returns the first position in @a candidates that can be reached from the actor.
    virtual bool findReachablePosInList(TargetPosList& candidates, sead::Vector3f* out);
    /// Asks the nav mesh character to compute a path through the positions in @a candidates.
    virtual void requestPathToCandidates(TargetPosList& candidates);
    /// Called when the "見まわす" child has finished looking around.
    virtual void onLookAroundFinished() { setFailed(); }
    /// Returns the position the nav mesh search found, if there is one.
    virtual bool getFoundPathPos(sead::Vector3f* out);

    /// Makes the "直進" or the "回転" child move towards @a pos.
    void changeToMoveToTargetPos(const sead::Vector3f& pos);
    /// Returns the state of the nav mesh search, or -1 if there is no nav search control.
    s32 getPathState() const;
    /// Resets the state of the nav mesh search.
    void clearPathState();
    /// Reads the goal position of the nav mesh search while holding the nav mesh character's
    /// lock.
    bool getFoundPathPosLockedMaybe(sead::Vector3f* out);
    /// Reads the position of the result of the last nav mesh search while holding the nav mesh
    /// character's lock.
    bool getSearchResultPosLockedMaybe(sead::Vector3f* out);

    /// Makes the "見まわす" child look around.
    void changeToLookAround();

    /// Returns the distance within which the actor can attack its target.
    f32 getReachDist();
    bool isCurrentChildMove();
    bool isCurrentChildGoStraight();
    bool isCurrentChildGoStraightOrMove();

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mReachTargetArea_s{};
    // static_param at offset 0x48
    const float* mTurnStartAng_s{};
    // 0x50
    uking::act::NavSearchControl* mSearchControl{};
    // 0x58
    sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(NavMove, 0x68);

/// Clears @a dst and copies the positions in @a src into it, keeping at most as many positions as
/// @a dst has room for.
/// The body (0x710038520c) is sead::ObjList's out-of-line copy routine, which is not declared in
/// our sead headers yet; only its signature is known. This declaration is a stop-gap until the
/// lib gap is fixed: calls should go to that sead routine directly once it is declared.
void copyTargetPosList(NavMove::TargetPosList& dst, const NavMove::TargetPosList& src);

}  // namespace uking::ai
