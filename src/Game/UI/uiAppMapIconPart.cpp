#include "Game/UI/uiAppMapIconPart.h"

#include <heap/seadHeap.h>

#include "Game/UI/uiMapAppDataMgr.h"

namespace uking::ui {

class MapIconVillageEntry;
class MapIconHatagoEntry;
class MapIconDungeonEntry;
class MapIconDungeonDLCEntry;
class MapIconTowerEntry;
class MapIconStartPointEntry;
class MapIconEtcEntry;
class MapIconCastleEntry;
class MapIconElectricEntry;
class MapIconFireEntry;
class MapIconWaterEntry;
class MapIconWindEntry;
class MapIconShopYadoyaEntry;
class MapIconShopBouguEntry;
class MapIconShopYorozuEntry;
class MapIconShopColorEntry;
class MapIconShopJewelEntry;
class MapIconLaboEntry;
class MapIconLocationNameEntry;
class MapIconKologEntry;
class MapIconHorseBtnEntry;
class MapIconYunboEntry;
class MapIconWolfLinkEntry;
class MapIconBikeBtnDLCEntry;
class MapIconChallengeEntry;
class MapIconPointGuideEntry;
class MapIconMapNameEntry;
class MapIconDeadEntry;
class MapIconPlayerEntry;
class MapIconGuardianEntry;
class MapIconStampEntry;
class MapIconPinBtnEntry;
class MapIconWarpDLCEntry;

void AppMapIconPart::createIconEntries(sead::Heap* heap) {
    // MapAppDataMgr numbers the icons of every type in a different order than the widget lists
    // below, so the type of each list has to be looked up. The type is kept in a volatile local
    // so that it is re-read from the stack for every list, like in the original.
    {
        volatile s32 type = 0;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[0].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 1;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[1].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 2;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[2].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 17;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[3].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 3;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[4].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 4;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[5].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 5;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[6].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 6;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[7].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 7;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[8].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 8;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[9].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 9;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[10].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 10;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[11].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 11;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[12].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 12;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[13].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 13;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[14].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 14;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[15].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 15;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[16].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 16;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[17].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 32;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[18].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 18;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[19].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 19;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[20].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 20;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[21].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 21;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[22].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 31;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[23].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 22;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[24].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 23;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[25].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 24;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[26].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 25;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[27].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 26;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[28].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 27;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[29].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 28;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[30].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 29;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[31].allocBuffer(num, heap, 8);
    }
    {
        volatile s32 type = 30;
        const s32 num = MapAppDataMgr::instance()->mIconNums[type];
        if (num > 0)
            mIconEntries[32].allocBuffer(num, heap, 8);
    }
    createParts<MapIconVillageEntry>(heap, "Pa_MapIconVillage_", mIconEntries[0].capacity(),
                                     sead::SafeString::cEmptyString);
    createParts<MapIconHatagoEntry>(heap, "Pa_MapIconHatago_", mIconEntries[1].capacity(),
                                    sead::SafeString::cEmptyString);
    createParts<MapIconDungeonEntry>(heap, "Pa_MapIconDungeon_", mIconEntries[2].capacity(),
                                     sead::SafeString::cEmptyString);
    createParts<MapIconDungeonDLCEntry>(heap, "Pa_MapIconDungeonDLC_", mIconEntries[3].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconTowerEntry>(heap, "Pa_MapIconTower_", mIconEntries[4].capacity(),
                                   sead::SafeString::cEmptyString);
    createParts<MapIconStartPointEntry>(heap, "Pa_MapIconStartPoint_", mIconEntries[5].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconEtcEntry>(heap, "Pa_MapIconEtc_", mIconEntries[6].capacity(),
                                 sead::SafeString::cEmptyString);
    createParts<MapIconCastleEntry>(heap, "Pa_MapIconCastle_", mIconEntries[7].capacity(),
                                    sead::SafeString::cEmptyString);
    createParts<MapIconElectricEntry>(heap, "Pa_MapIconElectric_", mIconEntries[8].capacity(),
                                      sead::SafeString::cEmptyString);
    createParts<MapIconFireEntry>(heap, "Pa_MapIconFire_", mIconEntries[9].capacity(),
                                  sead::SafeString::cEmptyString);
    createParts<MapIconWaterEntry>(heap, "Pa_MapIconWater_", mIconEntries[10].capacity(),
                                   sead::SafeString::cEmptyString);
    createParts<MapIconWindEntry>(heap, "Pa_MapIconWind_", mIconEntries[11].capacity(),
                                  sead::SafeString::cEmptyString);
    createParts<MapIconShopYadoyaEntry>(heap, "Pa_MapIconShopYadoya_", mIconEntries[12].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconShopBouguEntry>(heap, "Pa_MapIconShopBougu_", mIconEntries[13].capacity(),
                                       sead::SafeString::cEmptyString);
    createParts<MapIconShopYorozuEntry>(heap, "Pa_MapIconShopYorozu_", mIconEntries[14].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconShopColorEntry>(heap, "Pa_MapIconShopColor_", mIconEntries[15].capacity(),
                                       sead::SafeString::cEmptyString);
    createParts<MapIconShopJewelEntry>(heap, "Pa_MapIconShopJewel_", mIconEntries[16].capacity(),
                                       sead::SafeString::cEmptyString);
    createParts<MapIconLaboEntry>(heap, "Pa_MapIconLabo_", mIconEntries[17].capacity(),
                                  sead::SafeString::cEmptyString);
    createParts<MapIconLocationNameEntry>(heap, "Pa_LocationName_", mIconEntries[18].capacity(),
                                          sead::SafeString::cEmptyString);
    createParts<MapIconKologEntry>(heap, "", mIconEntries[19].capacity(), "P_KologIcon_00");
    createParts<MapIconHorseBtnEntry>(heap, "Pa_HorseBtn_", mIconEntries[20].capacity(),
                                      sead::SafeString::cEmptyString);
    createParts<MapIconYunboEntry>(heap, "Pa_MapIconYunbo_", mIconEntries[21].capacity(),
                                   sead::SafeString::cEmptyString);
    createParts<MapIconWolfLinkEntry>(heap, "Pa_MapIconWolfLink_", mIconEntries[22].capacity(),
                                      sead::SafeString::cEmptyString);
    createParts<MapIconBikeBtnDLCEntry>(heap, "Pa_BikeBtnDLC_", mIconEntries[23].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconChallengeEntry>(heap, "Pa_MapIconChallenge_", mIconEntries[24].capacity(),
                                       sead::SafeString::cEmptyString);
    createParts<MapIconPointGuideEntry>(heap, "Pa_MapIconPointGuide_", mIconEntries[25].capacity(),
                                        sead::SafeString::cEmptyString);
    createParts<MapIconMapNameEntry>(heap, "Pa_MapName_", mIconEntries[26].capacity(),
                                     sead::SafeString::cEmptyString);
    createParts<MapIconDeadEntry>(heap, "Pa_MapIconDead_", mIconEntries[27].capacity(),
                                  sead::SafeString::cEmptyString);
    createParts<MapIconPlayerEntry>(heap, "Pa_MapIconPlayer_", mIconEntries[28].capacity(),
                                    sead::SafeString::cEmptyString);
    createParts<MapIconGuardianEntry>(heap, "Pa_MapIconGuardian_", mIconEntries[29].capacity(),
                                      sead::SafeString::cEmptyString);
    createParts<MapIconStampEntry>(heap, "", mIconEntries[30].capacity(), "P_StampIcon_00");
    createParts<MapIconPinBtnEntry>(heap, "Pa_PinBtn_", mIconEntries[31].capacity(),
                                    sead::SafeString::cEmptyString);
    createParts<MapIconWarpDLCEntry>(heap, "Pa_MapIconWarpDLC_", mIconEntries[32].capacity(),
                                     sead::SafeString::cEmptyString);

    mIconBtnLayout = mLayout->findPartsLayout("Pa_MapIconBtn_00");
    if (!mIconBtnLayout)
        return;

    mSelectAnimator = mIconBtnLayout->tryCreateAnimatorAuto("Select", true);
    if (mSelectAnimator)
        mSelectAnimator->StopAtMin();

    mDecideAnimator = mIconBtnLayout->tryCreateAnimatorAuto("Decide", true);
    if (mDecideAnimator)
        mDecideAnimator->StopAtMin();

    mTexPatternAnimator = mIconBtnLayout->tryCreateAnimatorAuto("TexPattern", true);
    if (mTexPatternAnimator)
        mTexPatternAnimator->StopAtMin();

    mColorAnimator = mIconBtnLayout->tryCreateAnimatorAuto("Color", true);
    if (mColorAnimator)
        mColorAnimator->StopAtMin();

    mLoopSAnimator = mIconBtnLayout->tryCreateAnimatorAuto("LoopS", true);
    if (mLoopSAnimator)
        mLoopSAnimator->StopAtMin();

    mSpAnimator = mIconBtnLayout->tryCreateAnimatorAuto("Sp", true);
    if (mSpAnimator)
        mSpAnimator->StopAtMin();

    mGuardianLoopAnimator = mIconBtnLayout->tryCreateAnimatorAuto("GardianLoop", true);
    if (mGuardianLoopAnimator)
        mGuardianLoopAnimator->StopAtMin();

    mGuardianStateAnimator = mIconBtnLayout->tryCreateAnimatorAuto("GardianState", true);
    if (mGuardianStateAnimator)
        mGuardianStateAnimator->StopAtMin();

    mHorseLoopAnimator = mIconBtnLayout->tryCreateAnimatorAuto("HorseLoop", true);
    if (mHorseLoopAnimator)
        mHorseLoopAnimator->StopAtMin();

    mHorseStateAnimator = mIconBtnLayout->tryCreateAnimatorAuto("HorseState", true);
    if (mHorseStateAnimator)
        mHorseStateAnimator->StopAtMin();

    mYunboLoopAnimator = mIconBtnLayout->tryCreateAnimatorAuto("YunboLoop", true);
    if (mYunboLoopAnimator)
        mYunboLoopAnimator->StopAtMin();

    mYunboStateAnimator = mIconBtnLayout->tryCreateAnimatorAuto("YunboState", true);
    if (mYunboStateAnimator)
        mYunboStateAnimator->StopAtMin();

    mWolfLinkLoopAnimator = mIconBtnLayout->tryCreateAnimatorAuto("WolfLinkLoop", true);
    if (mWolfLinkLoopAnimator)
        mWolfLinkLoopAnimator->StopAtMin();

    mWolfLinkStateAnimator = mIconBtnLayout->tryCreateAnimatorAuto("WolfLinkState", true);
    if (mWolfLinkStateAnimator)
        mWolfLinkStateAnimator->StopAtMin();

    mIconBtnLayout->startAnimCloseImpl_(false, true);

    mIconBtnDecideLayout = mLayout->findPartsLayout("Pa_MapIconBtnDecide_00");
    if (!mIconBtnDecideLayout)
        return;

    mBtnDecideSelectAnimator = mIconBtnDecideLayout->tryCreateAnimatorAuto("Select", true);
    if (mBtnDecideSelectAnimator)
        mBtnDecideSelectAnimator->StopAtMin();

    mBtnDecideDecideAnimator = mIconBtnDecideLayout->tryCreateAnimatorAuto("Decide", true);
    if (mBtnDecideDecideAnimator)
        mBtnDecideDecideAnimator->StopAtMin();

    mIconBtnDecideLayout->startAnimCloseImpl_(false, true);
}

}  // namespace uking::ui
