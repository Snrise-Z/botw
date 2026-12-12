#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class Bgm;

/// The boss battle BGM state forwarded to BattleBgmGroup::setBossBgmState.
struct BossBgmState {
    /* 0x00 */ u32 bgm_id;
    /* 0x04 */ u32 damage_state;
    /* 0x08 */ u8 flag_b;
    /* 0x09 */ u8 flag_done;
    /* 0x0c */ u32 flag_a;
};
KSYS_CHECK_SIZE_NX150(BossBgmState, 0x10);

/// A group of BGMs that are played together and share a battle state.
/// FIXME: incomplete. Only the interface used by the game code has been modelled.
class BattleBgmGroup {
public:
    virtual ~BattleBgmGroup();

    SEAD_RTTI_BASE(BattleBgmGroup)

    // TODO: the virtuals in slots 4-8 have not been decompiled yet.
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();

    /// Updates the state of the boss battle BGM.
    virtual void setBossBgmState(const BossBgmState& state);
};

/// 0x7100ffd79c: returns the battle BGM group, if any.
BattleBgmGroup* getBattleBgmGroup();

}  // namespace ksys::snd
