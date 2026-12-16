#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <prim/seadStorageFor.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

/// Number of "ref" entries an extra data entry can hold.
constexpr s32 cExtraDataRefNum = 16;

/// One of the references an extra data entry points at (a "ref" child element of the extra data
/// XML, e.g. a vegetation type with the scale range it is placed with).
struct ExtraDataRef {
    /// Link used while the reference sits in the entry's free list.
    ExtraDataRef* mNext;     // 0x00
    sead::SafeString mName;  // 0x08
    f32 mRatio;              // 0x18
    f32 mScaleMin;           // 0x1c
    f32 mScaleRange;         // 0x20
    s32 _24;                 // 0x24
};
KSYS_CHECK_SIZE_NX150(ExtraDataRef, 0x28);

/// An entry of the terrain extra data list (an element of the extra data XML). The entry list
/// links its entries through the two pointers at 0x3d0, which the list treats as a sead::ListNode.
class ExtraDataEntry {
public:
    ExtraDataEntry();

private:
    /// "id" attribute.
    u16 mId;                           // 0x00
    u8 _02[0x06];                      // 0x02
    sead::FixedSafeString<128> mName;  // 0x08
    f32 mWidth;                        // 0xa0
    f32 mDensity;                      // 0xa4
    /// References that are currently in use.
    sead::PtrArray<ExtraDataRef> mRefs;  // 0xa8
    /// Head of the free list the unused references are kept on.
    ExtraDataRef* mFreeRef;  // 0xb8
    /// Start of the inline storage the references are carved out of; only set by the constructor.
    ExtraDataRef* mRefNodes;  // 0xc0
    /// Storage for the references. The references are only constructed once they are handed out.
    sead::StorageFor<ExtraDataRef> mRefStorage[cExtraDataRefNum];  // 0xc8
    /// Pointer buffer backing mRefs.
    ExtraDataRef* mRefPointers[cExtraDataRefNum];  // 0x348
    /// Bit 0 is set when the "scale_random" attribute is present.
    u32 mFlags;             // 0x3c8
    ExtraDataEntry* mPrev;  // 0x3d0
    ExtraDataEntry* mNext;  // 0x3d8
};
KSYS_CHECK_SIZE_NX150(ExtraDataEntry, 0x3e0);

}  // namespace ksys::tera
