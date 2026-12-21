#include "Game/Actor/actBoneOffsetActorBind.h"

#include <cstring>

namespace uking::act {

BoneOffsetActorBind::BoneOffsetActorBind() {
    memcpy(&mOffsetMtx, &sead::Matrix34f::ident, sizeof(mOffsetMtx));
    mBindType = 0;
}

}  // namespace uking::act
