#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

MultiBoneActorBind20::MultiBoneActorBind20() : MultiBoneActorBind(20, mEntryStorage) {}

MultiBoneActorBind20::~MultiBoneActorBind20() {
    mEntries = nullptr;
}

}  // namespace ksys::act
