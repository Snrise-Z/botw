#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class SoundReverbAreaMgr;

/// Manages the sound effects of the sound system.
class FxMgr {
public:
    virtual ~FxMgr();

    u8 _8[0x48];                           // 0x08
    SoundReverbAreaMgr* mReverbAreaMgr{};  // 0x50
    u8 _58[0x80];                          // 0x58
};
KSYS_CHECK_SIZE_NX150(FxMgr, 0xd8);

}  // namespace ksys::snd
