#pragma once

#include <container/seadTList.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking {

/// A single "evil source" that the Master Sword reacts to (e.g. a Guardian).
///
/// The source is threaded into one of MasterSwordEvilSourceList's per-category lists so that
/// the damage manager can tell how close the player is to the nearest one.
class MasterSwordEvilSource {
public:
    explicit MasterSwordEvilSource(ksys::act::BaseProc* proc);
    virtual ~MasterSwordEvilSource();

    /// Registers this source in the list for @a category.
    void registerSource(s32 category, bool flag);
    /// Unregisters this source.
    void unregisterSource();
    /// Updates the distance to the player position @a pos.
    void updateDistance(const sead::Vector3f& pos);

private:
    friend class MasterSwordEvilSourceList;

    /* 0x08 */ sead::TListNode<MasterSwordEvilSource*> mListNode;
    /* 0x28 */ ksys::act::BaseProcLink mLink;
    /* 0x38 */ f32 mDistance;
    /* 0x3c */ u8 mOrder;
    /* 0x3d */ u8 _3d[0x3];  // never referenced; keeps mCategory at 0x40
    /* 0x40 */ u8 mCategory;
    /* 0x41 */ u8 mListId;
    /* 0x42 */ u8 mBucketId;
    /* 0x43 */ u8 mInactive;
};
KSYS_CHECK_SIZE_NX150(MasterSwordEvilSource, 0x48);

}  // namespace uking
