#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

MultiBoneActorBind12::MultiBoneActorBind12() : MultiBoneActorBind(12, mEntryStorage) {}

MultiBoneActorBind12::~MultiBoneActorBind12() {
    mEntries = nullptr;
}

}  // namespace ksys::act
