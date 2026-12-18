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
    /// call reset() out of line, exactly like the original.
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

protected:
    /// Always returns false: the bind is updated on demand, not after the world matrix update.
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override;
};
KSYS_CHECK_SIZE_NX150(BoneCopyActorBind, 0x48);

}  // namespace ksys::act
