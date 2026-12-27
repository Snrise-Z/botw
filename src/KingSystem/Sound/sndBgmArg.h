#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include "KingSystem/Sound/sndBgmSLinkUser.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Argument used to construct a Bgm instance.
struct BgmArg {
    u32 type;
    BgmSLinkUser::LoadMode loadMode;
    sead::Heap* heap;
};
KSYS_CHECK_SIZE_NX150(BgmArg, 0x10);

}  // namespace ksys::snd
