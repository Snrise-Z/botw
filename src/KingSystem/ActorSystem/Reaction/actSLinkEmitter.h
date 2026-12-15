#pragma once

#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::reaction {

/// Holds the xlink sound-link handles that belong to a single emitter and fades them on shutdown.
class SLinkEmitter {
public:
    SLinkEmitter();
    virtual ~SLinkEmitter();

    /// Fades every active handle and returns its node to the internal pool.
    void clear();

private:
    /// A pooled sound-link handle together with the actor it was emitted for.
    struct Node {
        /* 0x00 */ act::Actor* mProc = nullptr;
        /* 0x08 */ xlink2::HandleSLink mHandle;
        /// Set once the node has emitted a sound link; cleared when it is faded.
        /* 0x18 */ bool mHasEmitted = false;
    };

    /// Buckets of reaction actors that sound links may be emitted through.
    /* 0x08 */ sead::ObjArray<sead::PtrArray<act::Actor>> mProcBuckets;
    /// Flattened, distance-sorted view of `mProcBuckets` used while updating.
    /* 0x28 */ sead::PtrArray<act::Actor> mProcs;
    /// Pool of sound-link handle nodes.
    /* 0x38 */ sead::ObjArray<Node> mNodes;
    /* 0x58 */ sead::FixedSafeString<64> mName;
    /// Actor whose XLink user is used to emit sound links.
    /* 0xb0 */ act::Actor* mProc = nullptr;
};
KSYS_CHECK_SIZE_NX150(SLinkEmitter, 0xb8);

}  // namespace ksys::reaction
