#pragma once

#include <container/seadTList.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

class MasterSwordEvilSource;

/// Holds the Master Sword "evil sources" split into one list per source category.
///
/// Every list is protected by its own critical section because sources are registered and
/// looked up from different threads. A bucket also keeps a monotonically increasing counter so
/// that registrations can be ordered.
class MasterSwordEvilSourceList {
public:
    MasterSwordEvilSourceList();
    virtual ~MasterSwordEvilSourceList();

    /// Adds @a source to the list for its category.
    void add(MasterSwordEvilSource* source);
    /// Removes @a source from the list for its category.
    void remove(MasterSwordEvilSource* source);
    /// Returns the distance to the nearest source that is close to the player.
    /// When @a useAll is true, sources flagged as inactive are considered as well.
    f32 getNearestDist(bool useAll);
    /// Recomputes @a source's distance to @a pos and reorders its list.
    void updateDistance(const sead::Vector3f& pos, MasterSwordEvilSource* source);

private:
    /// The list of sources belonging to a single category.
    struct Bucket {
        Bucket() = default;
        virtual ~Bucket() = default;

        /* 0x08 */ sead::TList<MasterSwordEvilSource*> mList;
        /* 0x20 */ sead::CriticalSection mLock;
        /* 0x60 */ s32 mNextId = 0;
    };
    KSYS_CHECK_SIZE_NX150(Bucket, 0x68);

    /* 0x08 */ Bucket mBuckets[3];
    /* 0x140 */ s32 mNextId = 0;
};
KSYS_CHECK_SIZE_NX150(MasterSwordEvilSourceList, 0x148);

}  // namespace uking
