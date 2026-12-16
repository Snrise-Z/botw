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

    /// Removes the entry with the given name, destroying its value and recycling it into the
    /// value free list before dropping the node from the map. A missing name is ignored.
    void erase(const sead::SafeString& name) {
        sead::Delegate1<NodeMap, T*> destroy(this, &NodeMap::destroyValue);
        eraseEntry(name, destroy);
    }

private:
    void destroyValue(T* value) {
        value->~T();
        mFreeList.free(value);
    }

    /// Locates the entry with the given name and, if it is present, destroys and recycles its
    /// value through @a destroy before removing the node from the map.
    void eraseEntry(const sead::SafeString& name, const sead::Delegate1<NodeMap, T*>& destroy);

    sead::FreeList mFreeList;  // 0x60

    /// Delegate used to erase entries by name; installed by allocBuffer().
    sead::Delegate1<NodeMap, const sead::SafeString&> mEraseByNameDelegate;  // 0x70
};

extern template class NodeMap<LayerHandle>;
extern template class NodeMap<CameraMgrTask>;

}  // namespace ksys::vlt
