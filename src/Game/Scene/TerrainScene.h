#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the singleton disposer destructor is implemented so far.
class TerrainScene {
    SEAD_SINGLETON_DISPOSER(TerrainScene)

private:
    ksys::res::Handle mResHandle;  // 0x20
    u8 _70[0xf8 - 0x70];
};
KSYS_CHECK_SIZE_NX150(TerrainScene, 0xf8);

}  // namespace uking
