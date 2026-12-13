#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Sound/sndBattleTensionState.h"
#include "KingSystem/Sound/sndBossBgmState.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// A group of BGMs that are played together and share a battle state.
/// FIXME: incomplete. Only the interface used by the game code has been modelled.
class BattleBgmGroup {
public:
    virtual ~BattleBgmGroup();

    SEAD_RTTI_BASE(BattleBgmGroup)

    // TODO: the virtuals in slots 4-7 have not been decompiled yet.
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();

    /// Updates the battle tension state used to select the battle BGM.
    virtual void setBattleTensionState(const BattleTensionState& state);

    /// Updates the state of the boss battle BGM.
    virtual void setBossBgmState(const BossBgmState& state);
};

/// 0x7100ffd79c: returns the battle BGM group, if any.
BattleBgmGroup* getBattleBgmGroup();

}  // namespace ksys::snd
