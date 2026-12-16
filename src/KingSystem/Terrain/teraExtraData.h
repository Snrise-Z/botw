#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <prim/seadStorageFor.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

/// Number of entries an extra data entry can hold in its reference pool.
constexpr s32 cExtraDataRefNum = 16;

/// One of the references an extra data entry points at. Entries are created by 0x710111a4dc from
/// the child elements of the extra data XML and filled in by 0x71012ff698.
struct ExtraDataRef {
    /// Link used while the reference sits in the entry's free list.
    ExtraDataRef* mNext;     // 0x00
    sead::SafeString mName;  // 0x08
    /// Only written by 0x71012ff698; their meaning is not known yet.
    f32 _18;  // 0x18
    f32 _1c;  // 0x1c
    f32 _20;  // 0x20
    s32 _24;  // 0x24
};
KSYS_CHECK_SIZE_NX150(ExtraDataRef, 0x28);

/// An entry of the terrain extra data list. The list holds its entries in a sead::ListNode at
/// 0x3d0, which is also the node offset the list uses.
class ExtraDataEntry {
public:
    ExtraDataEntry();

private:
    /// Filled in from the "id" attribute of the extra data XML (see 0x710111a4dc).
    u16 mId;       // 0x00
    u8 _02[0x06];  // 0x02
    /// Filled in from the "name" attribute of the extra data XML.
    sead::FixedSafeString<128> mName;  // 0x08
    /// Filled in from the "width" attribute of the extra data XML.
    f32 mWidth;  // 0xa0
    /// Filled in from the "density" attribute of the extra data XML.
    f32 mDensity;  // 0xa4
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
    /// Flags word, zeroed by the constructor. 0x710111a4dc sets bit 0 from an XML attribute whose
    /// name has not been cross-checked yet.
    u32 mFlags;                // 0x3c8
    sead::ListNode mListNode;  // 0x3d0
};
KSYS_CHECK_SIZE_NX150(ExtraDataEntry, 0x3e0);

}  // namespace ksys::tera
