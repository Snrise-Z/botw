#pragma once

#include "KingSystem/Sound/sndBgm.h"

namespace ksys::snd {

/// Base class of event BGMs. FIXME: only the members needed by other decompiled code are
/// modelled.
class EventBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(EventBgm, Bgm)
    explicit EventBgm(const BgmArg& arg);

private:
    u8 _28[0x1c0];  // 0x28
};

}  // namespace ksys::snd
