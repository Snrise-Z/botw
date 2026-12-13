#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"

namespace ksys::act {

AwarenessSourcePool::AwarenessSourcePool() = default;

AwarenessSource* AwarenessSourcePool::getSource(s32 index) const {
    return mSources[index];
}

}  // namespace ksys::act
