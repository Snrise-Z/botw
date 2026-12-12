#pragma once

#include <heap/seadDisposer.h>
#include <thread/seadSpinLock.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

/// Manages the positions the player is reset to (e.g. after falling out of the world).
class PlayerResetPosMgr {
    SEAD_SINGLETON_DISPOSER(PlayerResetPosMgr)

public:
    // TODO: the rest of the class has not been decompiled yet.

private:
    // Layout of the reset position storage (count, entries and current target) is not
    // modelled yet; only the lock guarding it is needed by the disposer destructor.
    u8 _20[0x448 - 0x20];          // 0x20
    sead::SpinLock mResetPosLock;  // 0x448
    u8 _458[0x478 - 0x458];        // 0x458
};
KSYS_CHECK_SIZE_NX150(PlayerResetPosMgr, 0x478);

}  // namespace uking
