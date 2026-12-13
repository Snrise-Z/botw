#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Top-level header of an "AMTA" audio meta file. All offsets are relative to the start of the
/// file and point to the record tables described below.
struct AudioMetaHeader {
    u32 mMagic;              // 0x00
    u16 mBom;                // 0x04
    u16 mVersion;            // 0x06
    u32 mFileSize;           // 0x08
    u32 mInfoOffset;         // 0x0c
    u32 mEntryTableOffset;   // 0x10
    u32 mParamTableOffset;   // 0x14 (version 0x100: string table)
    u32 mStringTableOffset;  // 0x18 (version 0x300 and above)
};

}  // namespace aal
