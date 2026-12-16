#include "KingSystem/Volante/vltNodeMap.h"

#include "KingSystem/Volante/vltCameraMgrTask.h"
#include "KingSystem/Volante/vltLayerHandle.h"

namespace ksys::vlt {

template <typename T>
NodeMap<T>::NodeMap() {}

template <typename T>
void NodeMap<T>::eraseEntry(const sead::SafeString& name,
                            const sead::Delegate1<NodeMap, T*>& destroy) {
    auto* node = this->mMap.find(name);
    if (!node)
        return;

    destroy(node->value());
    this->mMap.erase(name);
}

// The NodeMap template's ctor/dtor are visible here so the compiler can inline CameraMgrTask's
// member construction and destruction, as the original does. LayerMgrTask's ctor/dtor live in
// another TU and call the out-of-line NodeMap functions instead.

CameraMgrTask::CameraMgrTask(const sead::TaskConstructArg& arg)
    : sead::CalculateTask(arg, "vlt::CameraMgrTask") {}

// NON_MATCHING: sead's TreeMapImpl only declares the delegate-templated forEach, so the map
// teardown is emitted as that equivalent inline instantiation instead of the out-of-line
// forEach(IDelegate1&) overload the original uses; the same difference as NodeMapBase's dtor.
CameraMgrTask::~CameraMgrTask() = default;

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

// Delegates that are constructed locally by the entry-erasing helpers, which are not decompiled
// yet. Their void return type means the (unrecovered) argument types do not affect the code, so
// they are representative.
namespace sead {
template class Delegate2<ksys::vlt::NodeMap<ksys::vlt::LayerHandle>, void*, void*>;
template class Delegate2<ksys::vlt::NodeMap<ksys::vlt::LayerHandle>::Map, void*, void*>;
}  // namespace sead
