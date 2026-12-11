#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// The trash counterpart of uking::act::CreatePlayerEquipActorMgr. Only the singleton
// machinery has been decompiled so far; the rest of the class is still TODO.
class CreatePlayerTrashActorMgr {
    SEAD_SINGLETON_DISPOSER(CreatePlayerTrashActorMgr)
    CreatePlayerTrashActorMgr();
    virtual ~CreatePlayerTrashActorMgr();
};

}  // namespace uking
