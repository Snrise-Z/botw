#pragma once

#include <container/seadListImpl.h>

namespace gsys {

/// Intrusive list that owns the snapshot textures registered with a SnapshotTextureMgr.
/// The textures embed their list node at a fixed offset, so the list node is erased
/// directly rather than looked up through an offset.
class SnapshotTextureList : public sead::ListImpl {
public:
    using sead::ListImpl::erase;
    using sead::ListImpl::pushBack;
};

}  // namespace gsys
