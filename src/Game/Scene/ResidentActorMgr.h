#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class ResidentActorMgr {
    SEAD_SINGLETON_DISPOSER(ResidentActorMgr)

public:
    ResidentActorMgr();

private:
    // TODO: model the heap, actor arrays and handle pools once the rest of this class is
    // decompiled.
    u8 _20[0x938 - 0x20];

public:
    // 0x938
    ksys::res::Handle mRes;
};

KSYS_CHECK_SIZE_NX150(ResidentActorMgr, 0x988);

}  // namespace uking
