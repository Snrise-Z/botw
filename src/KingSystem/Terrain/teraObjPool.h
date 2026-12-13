#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

/// A node of an ObjPool.
struct ObjPoolNode {
    u64 mKey;    // 0x00
    u32 mValue;  // 0x08
};

/// A pool of pre-allocated nodes. Nodes are handed out from a free list; the pool also keeps
/// pointers to the nodes that are currently in use, like sead::ObjArray does.
class ObjPool : public sead::ObjArray<ObjPoolNode> {
public:
    /// Describes how much storage to allocate and where.
    struct AllocParam {
        sead::Heap* heap;  // 0x00
        s32 count;         // 0x08
    };

    // Not decompiled yet.
    ObjPool();
    bool allocBuffer(const AllocParam& param);
    void freeBuffer();
    void reset();

private:
    u16 _20;    // 0x20
    u8 mFlags;  // 0x22
};
KSYS_CHECK_SIZE_NX150(ObjPool, 0x28);

}  // namespace ksys
