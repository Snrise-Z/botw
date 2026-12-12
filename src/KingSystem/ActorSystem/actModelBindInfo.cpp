#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include <cstring>

namespace ksys::act {

ModelBindInfo::ModelBindInfo() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    _98 = 0;
}

}  // namespace ksys::act
