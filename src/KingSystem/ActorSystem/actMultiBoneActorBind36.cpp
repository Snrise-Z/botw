#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

MultiBoneActorBind36::MultiBoneActorBind36() : MultiBoneActorBind(36, mEntryStorage) {}

MultiBoneActorBind36::~MultiBoneActorBind36() {
    mEntries = nullptr;
}

}  // namespace ksys::act
