#include "KingSystem/ActorSystem/actActorBind.h"

namespace ksys::act {

ActorBind::ActorBind() {
    mSyncPhysicsMtx = true;
    mAccessingProcOverride = nullptr;
}

void ActorBind::resetKey(BaseProcLink*) {}

}  // namespace ksys::act
