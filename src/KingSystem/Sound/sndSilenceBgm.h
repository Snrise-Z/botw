#pragma once

#include "KingSystem/Sound/sndBgm.h"
#include "KingSystem/Sound/sndBgmArg.h"

namespace ksys::snd {

/// Bgm that silences other music while special (e.g. "animal master") music plays.
class SilenceBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(SilenceBgm, Bgm)

    explicit SilenceBgm(const BgmArg& arg);

private:
    void init(const BgmArg& arg);
};

}  // namespace ksys::snd
