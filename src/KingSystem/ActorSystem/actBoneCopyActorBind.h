#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}  // namespace gsys

namespace ksys::act {

/// Binds a copy of another actor's bones.
class BoneCopyActorBind : public ActorBind {
public:
    BoneCopyActorBind();
    /// The destructor is defined inline so that a containing class's destructor can inline it and
    /// call reset() out-of-line, exactly like the original.
    ///
    /// NON_MATCHING: codegen only: reset() is defined out of line, so the comdat copy of this
    /// destructor that the linker keeps from a translation unit which does not see reset() calls it
    /// instead of inlining it (the copy in this class's own translation unit inlines it); the
    /// teardown order is identical either way.
    virtual ~BoneCopyActorBind() { reset(); }

    /// Allocates the bone entry array for @a model on @a heap.
    void init(sead::Heap* heap, gsys::Model* model);
    /// Releases the bone entry array.
    void reset();

    struct Entry {
        /* 0x00 */ gsys::BoneAccessKeyEx mKeyA;
        /* 0x38 */ gsys::BoneAccessKeyEx mKeyB;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x70);

private:
    /// Number of entries the array can hold; the size of the @a mEntries array.
    /* 0x28 */ s32 mCapacity = 0;
    /* 0x30 */ Entry* mEntries = nullptr;
    /// Number of entries that have a resolved bone key and are used for copying.
    /* 0x38 */ s32 mNumEntries = 0;
    /* 0x3c */ u32 mIsAllocated = 0;
    /// When set, the destination actor's scale (mScale) is kept instead of being copied from
    /// the parent actor; its matrix is copied either way.
    /* 0x40 */ bool mKeepScale = false;
};
KSYS_CHECK_SIZE_NX150(BoneCopyActorBind, 0x48);

}  // namespace ksys::act
