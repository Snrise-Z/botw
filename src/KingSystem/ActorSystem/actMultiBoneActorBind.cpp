#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

#include <cstring>

namespace ksys::act {

MultiBoneActorBindEntry::MultiBoneActorBindEntry() {
    memcpy(&mMtx, &sead::Matrix34f::ident, sizeof(mMtx));
    mFlags.makeAllZero();
}

// NON_MATCHING: the vtable is stored before the member writes instead of at the end.
MultiBoneActorBind::MultiBoneActorBind(s32 numEntries, MultiBoneActorBindEntry* entries) {
    if (numEntries > 0 && entries) {
        mCount = numEntries;
        mEntries = entries;
    } else {
        mCount = 0;
        mEntries = nullptr;
    }
}

MultiBoneActorBind::~MultiBoneActorBind() {
    if (mEntries) {
        delete[] mEntries;
        mEntries = nullptr;
        mCount = 0;
    }
}

}  // namespace ksys::act
