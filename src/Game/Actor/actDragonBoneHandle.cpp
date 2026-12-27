#include "Game/Actor/actDragonBoneHandle.h"

namespace uking::act {

DragonBoneHandle::~DragonBoneHandle() = default;

void DragonBoneHandle::setName(const sead::SafeString& name) {
    if (isBound())
        return;

    mName = name;
    mKey.getKey().reset();
}

bool DragonBoneHandle::searchBone(const gsys::Model* model) {
    mKey.search(model, mName);
    return mKey.isValid();
}

}  // namespace uking::act
