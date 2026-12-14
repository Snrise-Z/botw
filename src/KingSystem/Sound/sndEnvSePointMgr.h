#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class EnvSeEmitPointList;

/// Manages the environment sound points used by the EnvSeEmitPoint actors.
///
/// FIXME: incomplete. Only the fields read by the EnvSeEmitPoint actions are named;
/// the remaining regions keep their raw layout.
class EnvSePointMgr {
public:
    virtual ~EnvSePointMgr() = default;

private:
    // 0x08 .. 0x20
    u8 _8[0x18]{};

public:
    // 0x20: the lists of emit points that are currently playing a sound.
    EnvSeEmitPointList* mEmitPointList{};

private:
    // 0x28 .. 0xa0
    u8 _28[0x78]{};

public:
    // 0xa0: blocks (re)starting playback while set.
    bool mIsChanging{};

private:
    // 0xa1 .. 0xe0
    u8 _a1[0x3f]{};

public:
    // 0xe0: current value of the environment fade fader.
    f32 mFadeLevel{};

private:
    // 0xe4 .. 0x140
    u8 _e4[0x5c]{};

public:
    // 0x140: overrides the time of day when >= 0 (e.g. noon for AocField).
    f32 mTimeOverride{};

private:
    // 0x144 .. 0x160
    u8 _144[0x1c]{};
};
KSYS_CHECK_SIZE_NX150(EnvSePointMgr, 0x160);
static_assert(offsetof(EnvSePointMgr, mIsChanging) == 0xa0);
static_assert(offsetof(EnvSePointMgr, mFadeLevel) == 0xe0);
static_assert(offsetof(EnvSePointMgr, mTimeOverride) == 0x140);

}  // namespace ksys::snd
