#include "Game/UI/AlbumPictureIndexTable.h"

#include <cstring>

namespace uking::ui {

AlbumPictureIndexTable::AlbumPictureIndexTable() {
    mIsInitialized = false;
    for (s32 i = 0; i < cNumUsedIndexWords; ++i)
        mUsedPictureIndices[i] = 0;
    for (s32 i = 0; i < cNumAlbumSlots; ++i)
        mPictureIndices[i] = -1;
}

// NON_MATCHING: codegen only. The bit scan over each 32-bit word is otherwise identical to the
// original, but clang unrolls the scan loop once instead of twice.
s32 AlbumPictureIndexTable::findFreePictureIndex() {
    init();

    for (u32 i = 0; i < cNumUsedIndexWords; ++i) {
        u32 word = mUsedPictureIndices[i];
        if (word == 0xffffffffu)
            continue;

        word = ~word;
        s32 bit = 0;
        while (!(word & 1)) {
            word >>= 1;
            ++bit;
        }

        const s32 index = i * 32 + bit;
        // The original accepts one more index than setPictureIndex's cMaxPictureIndex bound.
        return static_cast<u32>(index) < 0x1b1u ? index : -1;
    }
    return -1;
}

s32 AlbumPictureIndexTable::getPictureIndex(s32 index) {
    return ksys::gdt::getFlag_AlbumPictureIndex(index, false);
}

void AlbumPictureIndexTable::setPictureIndex(s32 slot, s32 index) {
    ksys::gdt::setFlag_AlbumPictureIndex(index, slot, false);
    markUsed(index);
}

// NON_MATCHING: codegen only. The original orders the duplicate-value checks and the table scan
// loops differently, so clang merges the two range checks into a conditional compare and arranges
// the stack frame and loop unrolling differently; the logic is identical.
s32 AlbumPictureIndexTable::getPictureSizeAndDedupeIndices(s32 index) {
    init();

    if (!isUsed(index))
        return -1;

    s32 values[cNumAlbumSlots] = {-1};
    bool needsDedupe = false;
    for (s32 i = 0; i < cNumAlbumSlots; ++i) {
        values[i] = ksys::gdt::getFlag_AlbumPictureIndex(i, false);
        for (s32 j = 0; j < i; ++j) {
            if (values[i] != -1 && values[j] != -1 && values[i] == values[j]) {
                values[i] = -1;
                needsDedupe |= values[j] == index;
            }
        }
    }

    if (!needsDedupe)
        return ksys::gdt::getFlag_AlbumPictureSize(index, false);

    for (s32 i = 0; i < cNumAlbumSlots; ++i) {
        s32 value = -1;
        for (s32 j = i; j < cNumAlbumSlots; ++j) {
            if (values[j] != -1) {
                value = values[j];
                break;
            }
        }
        ksys::gdt::setFlag_AlbumPictureIndex(value, i, false);
    }
    return -1;
}

void AlbumPictureIndexTable::setPictureSize(s32 index, s32 size) {
    ksys::gdt::setFlag_AlbumPictureSize(size, index, false);
}

void AlbumPictureIndexTable::findFreeAlbumSlot(s32* slot) {
    *slot = -1;
    for (u32 i = 0; i < cNumAlbumSlots; ++i) {
        if (ksys::gdt::getFlag_AlbumPictureIndex(i, false) == -1) {
            *slot = i;
            return;
        }
    }
}

void AlbumPictureIndexTable::findAlbumSlotByPictureIndex(s32* slot, s32 index) {
    for (u32 i = 0; i < cNumAlbumSlots; ++i) {
        if (ksys::gdt::getFlag_AlbumPictureIndex(i, false) == index) {
            *slot = i;
            return;
        }
    }
}

void AlbumPictureIndexTable::copyFromSaveSlotInfo(SaveSystem::SaveSlotInfo* info,
                                                  bool onlyIfValid) {
    if (onlyIfValid && !info->mIsValid)
        return;

    memcpy(mPictureIndices, info->mPictureIndices, sizeof(mPictureIndices));
}

void AlbumPictureIndexTable::copyToSaveSlotInfo(SaveSystem::SaveSlotInfo* info, bool onlyIfValid) {
    if (onlyIfValid && !info->mIsValid)
        return;

    memcpy(info->mPictureIndices, mPictureIndices, sizeof(mPictureIndices));
}

}  // namespace uking::ui
