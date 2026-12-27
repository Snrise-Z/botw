#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::act {

/// Controls the nav mesh search performed by an enemy actor.
/// Partial definition. Only the members used by decompiled code so far are modelled.
class NavSearchControl {
public:
    void reset();
    void update();

    ksys::phys::NavMeshCharacter* getImpl() const { return mImpl; }
    s32 getState() const { return mState; }
    void setState(s32 state) { mState = state; }

    /// 1 if the nav mesh search asked the AI to jump, 0 once the jump was started, -1 if a
    /// jump was not requested.
    s32 getJumpState() const { return mJumpState; }
    void clearJumpState() { mJumpState = 0; }

    /// Reads the result position only after the navigation search has returned a path.
    bool getSearchResultPos(sead::Vector3f* out) const {
        auto* impl = mImpl;
        if (!impl || (mState != 1 && mState != 3))
            return false;
        impl->mCS.lock();
        out->set(impl->getSearchResultPos());
        impl->mCS.unlock();
        return true;
    }

    /// Reads the nav mesh character's goal while a search is active.
    bool getSearchGoalPos(sead::Vector3f* out) const {
        auto* impl = mImpl;
        if (!impl || mState == -1)
            return false;
        impl->mCS.lock();
        out->set(impl->getSearchGoalPos());
        impl->mCS.unlock();
        return true;
    }

    /// The position the nav mesh search is heading for.
    const sead::Vector3f& getGoalPos() const { return mGoalPos; }

private:
    /* 0x0 */ ksys::phys::NavMeshCharacter* mImpl;
    /* 0x8 */ s32 mState;
    /* 0xc */ s32 mJumpState;
    /* 0x10 */ sead::Vector3f mGoalPos;
};

}  // namespace uking::act
