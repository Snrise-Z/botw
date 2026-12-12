#include "KingSystem/Volante/vltNodeMap.h"

#include "KingSystem/Volante/vltCameraMgrTask.h"
#include "KingSystem/Volante/vltLayerHandle.h"

namespace ksys::vlt {

template <typename T>
NodeMap<T>::NodeMap() {}

// NON_MATCHING: see NodeMapBase<T>::~NodeMapBase.
template <typename T>
NodeMap<T>::~NodeMap() {
    this->mMap.destroyAllValues();

    if (void* buffer = mFreeList.work())
        ::operator delete[](buffer);
    mFreeList.reset();
}

template class NodeMap<LayerHandle>;
template class NodeMap<CameraMgrTask>;

}  // namespace ksys::vlt
