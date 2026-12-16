#include "KingSystem/ActorSystem/actActorBind.h"

namespace ksys::act {

ActorBind::ActorBind() {
    mSyncPhysicsMtx = true;
    _20 = nullptr;
}

void ActorBind::resetKey(BaseProcLink*) {}

}  // namespace ksys::act
