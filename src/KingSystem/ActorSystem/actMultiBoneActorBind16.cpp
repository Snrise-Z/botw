#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

MultiBoneActorBind16::MultiBoneActorBind16() : MultiBoneActorBind(16, mEntryStorage) {}

MultiBoneActorBind16::~MultiBoneActorBind16() {
    mEntries = nullptr;
}

}  // namespace ksys::act
