#include "Game/Actor/actBoneHandleWithAccessKey.h"

#include <gsys/gsysModel.h>

namespace uking::act {

BoneHandleWithAccessKey::BoneHandleWithAccessKey() = default;

BoneHandleWithAccessKey::~BoneHandleWithAccessKey() = default;

bool BoneHandleWithAccessKey::search(const gsys::Model* model) {
    mKey.search(model, mName);
    return mKey.isValid();
}

}  // namespace uking::act
