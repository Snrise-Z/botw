#pragma once

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadObjList.h>
#include <container/seadStrTreeMap.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

namespace ksys::vlt {

class CameraMgrTask;
class LayerHandle;

/// Holds a map of names to objects of type @a T. The map owns the objects stored in it, and the
/// objects are allocated from a free list by the (owner-specific) derived class.
template <typename T>
class NodeMapBase {
public:
    NodeMapBase() = default;
    virtual ~NodeMapBase();

    /// Drops every entry from the map, recycling the objects it owns.
    virtual void clear() = 0;

    /// Removes the entry with the given name from the map, recycling its node.
    void erase(const sead::SafeString& name) { mMap.erase(name); }

protected:
    /// Destroys the value associated with every node when the map is dropped.
    class Map : public sead::StrTreeMap<32, T*> {
    public:
        using Base = sead::StrTreeMap<32, T*>;
        using BaseNode = sead::TreeMapNode<sead::SafeString>;
        using MapImpl = typename Base::MapImpl;

        void destroyAllValues() {
            sead::Delegate1<Map, BaseNode*> delegate(this, &Map::destroyValue);
            // NON_MATCHING: sead's TreeMapImpl only declares the delegate-templated forEach, so the
            // traversal is emitted as an equivalent inline instantiation instead of the out-of-line
            // IDelegate1 overload used by the original.
            if (this->mRoot)
                MapImpl::forEach(this->mRoot, delegate);

            // Rebuild the free list so that every node is available again.
            // sead::StrTreeMap does not expose its free list, so mirror its layout to reach it.
            struct Raw {
                void* root;
                sead::FreeList free_list;
                s32 size;
                s32 capacity;
            };
            auto* const raw = reinterpret_cast<Raw*>(this);
            raw->size = 0;
            raw->root = nullptr;
            raw->free_list.setWork(raw->free_list.work(), sizeof(typename Base::Node),
                                   raw->capacity);
        }

    private:
        void destroyValue(BaseNode* node) {
            static_cast<typename Base::Node*>(node)->value()->~T();
        }
    };

    Map mMap;                               // 0x08
    s32 _28 = -1;                           // 0x28
    sead::ObjList<sead::SafeString> mList;  // 0x30
};

extern template class NodeMapBase<LayerHandle>;
extern template class NodeMapBase<CameraMgrTask>;

}  // namespace ksys::vlt
