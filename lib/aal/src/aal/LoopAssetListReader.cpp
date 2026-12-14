#include "aal/LoopAssetListReader.h"

#include <codec/seadHashCRC32.h>
#include <prim/seadEndian.h>

namespace aal {

namespace {

// The tag is read from raw bytes so that it does not depend on the file's byte order.
constexpr u32 cMagic = 'B' | ('L' << 8) | ('A' << 16) | ('L' << 24);

inline u32 readTag(const u8* data) {
    return data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
}

}  // namespace

LoopAssetListReader::LoopAssetListReader(u8* data) {
    mList = nullptr;

    if (data == nullptr)
        return;

    ListData* list = reinterpret_cast<ListData*>(data);
    mList = list;

    if (readTag(data) != cMagic)
        return;

    const sead::Endian::Types endian = sead::Endian::markToEndian(mList->mBom);
    if (endian != sead::Endian::getHostEndian()) {
        mList->mBom = sead::Endian::swapU16(mList->mBom);
        mList->mNum = sead::Endian::swapU32(mList->mNum);
        for (s32 i = 0; i < mList->mNum; i++)
            mList->mNameHashes[i] = sead::Endian::swapU32(mList->mNameHashes[i]);
    }
}

bool LoopAssetListReader::contains(const sead::SafeStringBase<char>& name) const {
    if (mList == nullptr)
        return false;

    if (mList->mNum < 1)
        return false;

    const u32 name_hash = sead::HashCRC32::calcStringHash(name.cstr());

    u32 low = 0;
    u32 high = mList->mNum;
    while (true) {
        const u32 mid = (low + high) >> 1;
        const u32 hash = mList->mNameHashes[mid];
        if (hash == name_hash)
            return true;

        if (hash >= name_hash) {
            if (high == mid)
                return false;
            high = mid;
        } else {
            if (low == mid)
                return false;
            low = mid;
        }
    }
}

}  // namespace aal
