#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

// FIXME: incomplete. Only the member written by SoundOcclusionTagAction::m32 is named.
class Bgm {
public:
    Bgm() = default;
    virtual ~Bgm() = default;

private:
    // 0x8 .. 0x3c
    u8 _8[0x34]{};

public:
    // 0x3c: set to true when the occlusion level is at its maximum.
    bool mOccluded{};
};

/// 0x7100ffdc80: returns the currently playing Bgm, if any.
Bgm* getBgm();

}  // namespace ksys::snd
