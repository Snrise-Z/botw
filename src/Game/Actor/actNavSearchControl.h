#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {
class NavMeshCharacter;
}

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

private:
    /* 0x0 */ ksys::phys::NavMeshCharacter* mImpl;
    /* 0x8 */ s32 mState;
};

}  // namespace uking::act
