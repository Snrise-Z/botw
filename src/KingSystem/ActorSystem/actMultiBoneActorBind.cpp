#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"
#include <cstring>

namespace ksys::act {

MultiBoneActorBindEntry::MultiBoneActorBindEntry() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    _b0 = false;
}

}  // namespace ksys::act
