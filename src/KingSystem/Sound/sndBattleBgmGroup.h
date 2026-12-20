#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Sound/sndBattleTensionState.h"
#include "KingSystem/Sound/sndBossBgmState.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::snd {

/// A group of BGMs that are played together and share a battle state.
/// FIXME: incomplete. Only the interface used by the game code has been modelled.
class BattleBgmGroup {
public:
    virtual ~BattleBgmGroup();

    SEAD_RTTI_BASE(BattleBgmGroup)

    /// Allocates the group's BGM slots and registers the BGM tracks it plays.
    virtual void init(sead::Heap* heap);
    /// Per-frame update: refreshes or stops the group's BGM based on the environment.
    virtual void calc();
    /// Starts the group's BGM with the given fade-in time.
    virtual void start(f32 fade_in_time);
    /// Stops the group's BGM with the given fade-out time.
    virtual void stop(f32 fade_out_time);

    /// Updates the battle tension state used to select the battle BGM.
    virtual void setBattleTensionState(const BattleTensionState& state);

    /// Updates the state of the boss battle BGM.
    virtual void setBossBgmState(const BossBgmState& state);

    /// Tells the group that the battle is over and that its BGMs should finish.
    virtual void requestFinish();
};

/// 0x7100ffd79c: returns the battle BGM group, if any.
BattleBgmGroup* getBattleBgmGroup();

}  // namespace ksys::snd
