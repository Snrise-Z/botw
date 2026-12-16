#include "KingSystem/ActorSystem/actBoneCopyActorBind.h"

namespace ksys::act {

BoneCopyActorBind::BoneCopyActorBind() = default;

void BoneCopyActorBind::reset() {
    if (mIsAllocated) {
        if (mEntries) {
            delete[] mEntries;
            mEntries = nullptr;
            mCapacity = 0;
        }
        mIsAllocated = 0;
    }
}

}  // namespace ksys::act
