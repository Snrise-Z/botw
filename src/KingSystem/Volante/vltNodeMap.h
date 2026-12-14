#pragma once

#include "KingSystem/Volante/vltNodeMapBase.h"

namespace ksys::vlt {

class CameraMgrTask;
class LayerHandle;

template <typename T>
class NodeMap : public NodeMapBase<T> {
public:
    NodeMap();
    ~NodeMap() override;

    void clear() override;

    /// The type of the map that holds the entries, re-exported so it can be named by the
    /// out-of-line delegate instantiations.
    using Map = typename NodeMapBase<T>::Map;

private:
    sead::FreeList mFreeList;  // 0x60

    /// Delegate used to erase entries by name; installed by allocBuffer().
    sead::Delegate1<NodeMap, const sead::SafeString&> mEraseByNameDelegate;  // 0x70
};

extern template class NodeMap<LayerHandle>;
extern template class NodeMap<CameraMgrTask>;

}  // namespace ksys::vlt
