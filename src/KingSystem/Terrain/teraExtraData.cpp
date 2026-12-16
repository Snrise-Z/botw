#include "KingSystem/Terrain/teraExtraData.h"

namespace ksys::tera {

// NON_MATCHING: the same values are written to the same fields, but the compiler holds one of the
// storage addresses in a different register, stores the free-list links in a slightly different
// order and schedules the list node's initial stores before the pointer buffer setup instead of
// after it; only code generation differs.
ExtraDataEntry::ExtraDataEntry()
    : mId(0), mName(sead::SafeString::cEmptyString), mWidth(0.5f), mDensity(0.1f) {
    // The references are carved out of the entry's own storage, so they are all linked into the
    // free list up front.
    mFreeRef = mRefStorage[0].data();
    mRefNodes = mFreeRef;
    for (s32 i = 0; i < cExtraDataRefNum; ++i) {
        mRefStorage[i].data()->mNext =
            i + 1 < cExtraDataRefNum ? mRefStorage[i + 1].data() : nullptr;
    }

    mRefs.setBuffer(cExtraDataRefNum, mRefPointers);
    mFlags = 0;
}

}  // namespace ksys::tera
