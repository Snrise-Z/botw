#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Game/gameMiniGameTimerBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::game {

// TODO: incomplete. Only the singleton machinery and RTTI are decompiled so far.
class MiniGameTimerMgr : public MiniGameTimerBase {
    SEAD_RTTI_OVERRIDE(MiniGameTimerMgr, MiniGameTimerBase)
    SEAD_SINGLETON_DISPOSER(MiniGameTimerMgr)
    MiniGameTimerMgr();
};
KSYS_CHECK_SIZE_NX150(MiniGameTimerMgr, 0x40);

}  // namespace ksys::game
