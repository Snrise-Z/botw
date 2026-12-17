#pragma once

#include <basis/seadTypes.h>

#include "Game/Save/SaveSystem.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

// Bookkeeping for the album: which picture indices are in use and which save slot each album
// entry belongs to. The album can hold 0x30 pictures, and the picture indices are stored as a
// bitfield covering indices 0..0x1af.
class AlbumPictureIndexTable {
public:
    AlbumPictureIndexTable();

    s32 findFreePictureIndex();
    s32 getPictureIndex(s32 index);
    void setPictureIndex(s32 slot, s32 index);
    s32 getPictureSizeAndDedupeIndices(s32 index);
    void setPictureSize(s32 index, s32 size);
    void findFreeAlbumSlot(s32* slot);
    void findAlbumSlotByPictureIndex(s32* slot, s32 index);
    void copyFromSaveSlotInfo(SaveSystem::SaveSlotInfo* info, bool onlyIfValid);
    void copyToSaveSlotInfo(SaveSystem::SaveSlotInfo* info, bool onlyIfValid);

private:
    friend class uking::SaveSystem;

    static constexpr s32 cNumAlbumSlots = 0x30;
    static constexpr s32 cNumSaveSlots = 8;
    static constexpr s32 cNumUsedIndexWords = 14;
    static constexpr s32 cMaxPictureIndex = 0x1af;

    bool isUsed(s32 index) const {
        return (mUsedPictureIndices[index >> 5] & (1u << (index & 0x1f))) != 0;
    }

    void markUsed(s32 index) {
        if (index >= 0 && index <= cMaxPictureIndex)
            mUsedPictureIndices[index >> 5] |= 1u << (index & 0x1f);
    }

    void init() {
        if (mIsInitialized)
            return;

        ksys::gdt::Manager* manager = ksys::gdt::Manager::instance();
        SaveSystem* saveSystem = SaveSystem::instance();
        if (manager != nullptr && saveSystem != nullptr) {
            for (s32 i = 0; i < cNumUsedIndexWords; ++i)
                mUsedPictureIndices[i] = 0;

            for (s32 slot = 0; slot < cNumSaveSlots; ++slot) {
                auto* info = saveSystem->getSaveSlotInfo(slot);
                if (!info->mIsValid)
                    continue;

                for (s32 i = 0; i < cNumAlbumSlots; ++i)
                    markUsed(info->mPictureIndices[i]);
            }

            for (s32 i = 0; i < cNumAlbumSlots; ++i)
                markUsed(mPictureIndices[i]);

            mIsInitialized = true;
        }
    }

    bool mIsInitialized = false;                  // 0x00
    u8 _01[3];                                    // 0x01
    u32 mUsedPictureIndices[cNumUsedIndexWords];  // 0x04
    s32 mPictureIndices[cNumAlbumSlots];          // 0x3c
};
KSYS_CHECK_SIZE_NX150(AlbumPictureIndexTable, 0xfc);

}  // namespace uking::ui
