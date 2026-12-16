#pragma once

#include "Game/Scene/StageBinder.h"

namespace uking {

/// Dungeon (MainField) stage binder used when the player is inside a shrine or Divine Beast.
class MainFieldDungeonStageBinder : public StageBinder {
    SEAD_RTTI_OVERRIDE(MainFieldDungeonStageBinder, StageBinder)
public:
    ~MainFieldDungeonStageBinder() override;

    s32 getType() const override { return 2; }
    void setHeap(sead::Heap* heap) override { mHeap = heap; }
    s32 m6() const override { return mSaveSlot; }
    bool hasSaveSlotMaybe() const override { return m6() != -99; }
    const char* getMapName() const override { return mMapName; }
    const char* getMapArea() const override { return mMapArea; }
    const char* m10() const override { return mField10; }
    s32 getStartType() const override { return mStartType; }
    bool isTriggeredByStageSelect() const override { return mTriggeredByStageSelect; }

private:
    /* 0x20 */ sead::Heap* mHeap = nullptr;
    /* 0x28 */ char mMapName[0x38];
    /* 0x60 */ char mMapArea[0x38];
    /* 0x98 */ char mField10[0x38];
    /* 0xd0 */ u8 _d0[0x220 - 0xd0];
    /* 0x220 */ s32 mSaveSlot = 0;
    /* 0x224 */ s32 mStartType = 0;
    /* 0x228 */ bool mTriggeredByStageSelect = false;
    /* 0x229 */ u8 _229[0x230 - 0x229];
};
KSYS_CHECK_SIZE_NX150(MainFieldDungeonStageBinder, 0x230);

}  // namespace uking
