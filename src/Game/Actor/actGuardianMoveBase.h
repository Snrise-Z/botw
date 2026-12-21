#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actGuardianMoveDirCalc.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

class Guardian;

/// Controls the movement of a Guardian by gathering candidate positions and handing the resulting
/// direction to the Guardian actions. Only the interface used by the actions has been modelled.
class GuardianMoveBase {
    SEAD_RTTI_BASE(GuardianMoveBase)
public:
    virtual ~GuardianMoveBase() = default;

    /// A slot of the candidate position pool that collectPositions may fill in. Unused slots are
    /// chained together through mNext.
    struct TargetPosCandidate {
        TargetPosCandidate() {}
        union {
            TargetPosCandidate* mNext;
            sead::Vector3f mPos;
        };
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidate, 0x10);

    /// A preallocated pool of candidate destination positions together with the list of the
    /// positions that were picked. The picked candidates are stored as their positions, which
    /// are the first member of a slot.
    struct TargetPosCandidateList {
        static constexpr s32 cMaxNumCandidates = 16;

        TargetPosCandidateList() {
            mFreeList = mStorage;
            mNodes = mStorage;
            for (s32 i = 0; i < cMaxNumCandidates - 1; ++i)
                mStorage[i].mNext = &mStorage[i + 1];
            mStorage[cMaxNumCandidates - 1].mNext = nullptr;
            mCandidates.setBuffer(cMaxNumCandidates, mBuffer);
        }

        sead::PtrArray<sead::Vector3f> mCandidates;      // 0x00
        TargetPosCandidate* mFreeList = nullptr;         // 0x10
        TargetPosCandidate* mNodes = nullptr;            // 0x18
        TargetPosCandidate mStorage[cMaxNumCandidates];  // 0x20
        sead::Vector3f* mBuffer[cMaxNumCandidates];      // 0x120
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidateList, 0x1a0);

    /// Collects up to 16 candidate destination positions into @a list.
    virtual s32 collectPositions(TargetPosCandidateList* list);

    /// Applies the movement that the move direction calculator (see mMoveDirCalc) asked for.
    virtual void applyMove(Guardian::MoveCtl* move);

    /// Returns the rigid body of the Guardian that this controller moves.
    ksys::phys::RigidBody* getOwnerActorRigidBody() const;

    /// Returns whether the lowest bit of the controller state is set.
    bool isStateBitSet() const;

    /// Returns whether the Guardian is close to its target.
    bool isTargetClose() const;

protected:
    /* 0x08 */ Guardian* mOwnerActor = nullptr;
    /* 0x10 */ ksys::phys::RigidBody* mBody = nullptr;
    /// Mask of the legs that were grounded when the controller last moved the Guardian.
    /* 0x18 */ u32 mPrevGroundedLegMask = 0;
    /// State flags of the controller; bit 0 is checked by isStateBitSet (see calc).
    /* 0x1c */ u32 mStateFlags = 0;
    /// Position the controller last read the ground contact at.
    /* 0x20 */ sead::Vector3f mLastPos;
    /* 0x2c */ u8 _2c[0x24];

public:
    /// The action that provides the movement direction for the Guardian. It is set by the
    /// Guardian actions in enter_ and cleared again in leave_.
    /* 0x50 */ GuardianMoveDirCalc* mMoveDirCalc = nullptr;

protected:
    /* 0x58 */ u8 _58[0x68 - 0x58];
};
KSYS_CHECK_SIZE_NX150(GuardianMoveBase, 0x68);

}  // namespace uking::act
