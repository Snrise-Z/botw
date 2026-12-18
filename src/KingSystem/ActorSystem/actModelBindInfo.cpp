#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include <cstring>

namespace ksys::act {

ModelBindInfo::ModelBindInfo() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    mBindType = 0;
}

bool ModelBindInfo::updateAfterWorldMatrix(ksys::act::Actor* actor) {
    return false;
}

void ModelBindInfo::update(sead::Matrix34f* mtx) {}

void ModelBindInfo::resetKey(BaseProcLink*) {
    mKey.getKey().reset();
}

}  // namespace ksys::act
