#pragma once

#include <math/seadVector.h>

#include "Game/Scene/StageBinder.h"

namespace sead {
class DirectResource;
}

namespace uking {

/// Dungeon (MainField) stage binder used when the player is inside a shrine or Divine Beast.
class MainFieldDungeonStageBinder : public StageBinder {
    SEAD_RTTI_OVERRIDE(MainFieldDungeonStageBinder, StageBinder)
public:
    ~MainFieldDungeonStageBinder() override;

    s32 getType() const override { return 2; }
    void setHeap(sead::Heap* heap) override { mHeap = heap; }
    s32 getSaveSlot() const override { return mSaveSlot; }
    bool hasSaveSlotMaybe() const override { return getSaveSlot() != -99; }
    const sead::SafeString& getMapName() const override { return mMapName; }
    const sead::SafeString& getMapArea() const override { return mMapArea; }
    const sead::SafeString& getStageSelectEntryName() const override {
        return mStageSelectEntryName;
    }
    s32 getStartType() const override { return mStartType; }
    bool isTriggeredByStageSelect() const override { return mTriggeredByStageSelect; }

private:
    /// The binder embeds a stage-argument object at 0x10. Only its header and the environment
    /// archive it owns are modelled; the remaining fields of that object are laid out flat below.
    /* 0x10 */ u8 _10[0x8];                                  // argument object vtable
    /* 0x18 */ sead::DirectResource* mEnvArchive = nullptr;  // environment archive for the stage
    /* 0x20 */ sead::Heap* mHeap = nullptr;
    /* 0x28 */ sead::FixedSafeString<0x20> mMapName;
    /* 0x60 */ sead::FixedSafeString<0x20> mMapArea;
    /* 0x98 */ sead::FixedSafeString<0x100> mStageSelectEntryName;
    /* 0x1b0 */ sead::FixedSafeString<0x40> mPackName;  // defaults to "IndoorStage_Custom"
    /* 0x208 */ sead::Vector3f mSavePos;                // player position saved in the game data
    /* 0x214 */ sead::Vector3f mSavePosAngle;           // player yaw saved in the game data
    /* 0x220 */ s32 mSaveSlot = 0;
    /* 0x224 */ s32 mStartType = 0;
    /* 0x228 */ bool mTriggeredByStageSelect = false;
    /* 0x229 */ bool mIsAocField = false;
    /* 0x22a */ u8 _22a[0x6];
    /* 0x230 */ u8 _230[0x8];  // embedded object vtable
    /* 0x238 */ u8 _238[0x8];  // embedded object vtable
    /* 0x240 */ bool mIsDungeon = false;
    /* 0x241 */ u8 _241[0x7];
};
KSYS_CHECK_SIZE_NX150(MainFieldDungeonStageBinder, 0x248);

}  // namespace uking
