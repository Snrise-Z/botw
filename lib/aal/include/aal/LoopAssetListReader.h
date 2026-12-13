#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace aal {

/// Reads a "BLAL" loop asset list and allows querying whether an asset is a loop asset.
class LoopAssetListReader {
public:
    /// Header of a "BLAL" loop asset list, followed by one name hash per entry.
    struct ListData {
        u32 mMagic;          // 0x00
        u16 mBom;            // 0x04
        u16 mVersion;        // 0x06
        u32 mNum;            // 0x08
        u32 mNameHashes[1];  // 0x0c
    };

    explicit LoopAssetListReader(u8* data);

    /// Number of loop assets in the list.
    s32 getNum() const { return mList != nullptr ? mList->mNum : 0; }

    bool contains(const sead::SafeStringBase<char>& name) const;

private:
    ListData* mList;  // 0x00
};
static_assert(sizeof(LoopAssetListReader) == 0x8, "aal::LoopAssetListReader size mismatch");

}  // namespace aal
