#pragma once

#include <basis/seadTypes.h>
#include <prim/seadEndian.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Top-level header of an "AMTA" audio meta file. All offsets are relative to the start of the
/// file and point to the record tables described below.
struct AudioMetaHeader {
    u32 mMagic;              // 0x00
    u16 mBom;                // 0x04
    u16 mVersion;            // 0x06
    u32 _08;                 // 0x08
    u32 mInfoOffset;         // 0x0c
    u32 mEntryTableOffset;   // 0x10
    u32 mParamTableOffset;   // 0x14 (version 0x100: string table)
    u32 mStringTableOffset;  // 0x18 (version 0x300 and above)
};

/// Per-asset record in the "AMTA" info table.
struct AudioMetaInfo {
    u32 _00;             // 0x00
    u32 _04;             // 0x04
    u32 mStringOffset;   // 0x08
    u32 _0c;             // 0x0c
    u8 mCategory;        // 0x10
    u8 _11;              // 0x11
    u8 _12;              // 0x12
    u8 mFlags;           // 0x13
    u32 _14;             // 0x14
    u32 _18;             // 0x18
    u32 _1c;             // 0x1c
    u32 _20;             // 0x20
    u32 _24;             // 0x24
    u32 _28[16];         // 0x28
    f32 mAmplitudePeak;  // 0x68
};

/// Entry of the hash table referenced by AudioMetaHeader::mEntryTableOffset.
struct AudioMetaEntry {
    u32 _00;  // 0x00
    u32 _04;  // 0x04
    u32 _08;  // 0x08
    u32 _0c;  // 0x0c
};

struct AudioMetaEntryTable {
    u32 _00;                    // 0x00
    u32 _04;                    // 0x04
    u32 mCount;                 // 0x08
    AudioMetaEntry mEntries[];  // 0x0c
};

/// Entry of the table referenced by AudioMetaHeader::mParamTableOffset.
struct AudioMetaParam {
    u32 _00;  // 0x00
    u32 _04;  // 0x04
};

struct AudioMetaParamTable {
    u32 _00;                   // 0x00
    u32 _04;                   // 0x04
    u32 mCount;                // 0x08
    AudioMetaParam mParams[];  // 0x0c
};

/// Reader for the "AMTA" audio meta format.
class AudioMetaReader {
public:
    AudioMetaReader(const void* data, const char* name);

    f32 getAmplitudePeakValue() const;
    const char* getStringTable() const;

private:
    const void* mData;  // 0x00
};

KSYS_CHECK_SIZE_NX150(AudioMetaReader, 0x8);

}  // namespace aal
