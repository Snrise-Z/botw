#include "KingSystem/Volante/vltNodeMap.h"

#include "KingSystem/Volante/vltCameraMgrTask.h"
#include "KingSystem/Volante/vltLayerHandle.h"

namespace ksys::vlt {

// NON_MATCHING: sead's TreeMapImpl only declares the delegate-templated forEach, so the traversal
// is emitted as the equivalent inline instantiation instead of the out-of-line forEach(IDelegate1&)
// overload used by the original. This shifts a couple of instructions around the map teardown (the
// base destructor here is 8 bytes shorter). See NodeMapBase::Map::destroyAllValues.
template <typename T>
NodeMapBase<T>::~NodeMapBase() {
    mMap.destroyAllValues();
    mMap.clear();
    mMap.freeBuffer();
    mList.freeBuffer();
}

template <typename T>
NodeMap<T>::NodeMap() {}

// NON_MATCHING: see ~NodeMapBase.
template <typename T>
NodeMap<T>::~NodeMap() {
    this->mMap.destroyAllValues();

    if (void* buffer = mFreeList.work())
        ::operator delete[](buffer);
    mFreeList.reset();
}

template class NodeMapBase<LayerHandle>;
template class NodeMapBase<CameraMgrTask>;
template class NodeMap<LayerHandle>;
template class NodeMap<CameraMgrTask>;

}  // namespace ksys::vlt
