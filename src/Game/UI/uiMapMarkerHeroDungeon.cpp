#include "Game/UI/uiMapMarkerHeroDungeon.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadStringUtil.h>

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::ui {

// Prefix of the flag name the dungeon name is extracted from.
static sead::SafeString sLocationPrefix{"Location_"};
// Prefix the dungeon number is parsed from.
static sead::SafeString sDungeonPrefix{"Dungeon"};
// Prefix used to build the visibility flag name from the dungeon name.
static sead::SafeString sOpenPrefix{"Open_"};
// Prefix used to build the clear flag name from the dungeon name.
static sead::SafeString sClearPrefix{"Clear_"};
// Prefix used to build the treasure flag name from the dungeon name.
static sead::SafeString sCompleteTreasurePrefix{"CompleteTreasure_"};

// Icon kind and type for every marker kind, indexed by MapMarkerData::mKind.
static const s32 sMarkerIconKinds[][2] = {
    {0x0, 0x0},   {0x1, 0x1},   {0x2, 0x2},   {0x3, 0x3},   {0x4, 0x4},   {0x5, 0x5},
    {0x6, 0x6},   {0x7, 0x7},   {0x7, 0x8},   {0x7, 0x9},   {0x7, 0xa},   {0x8, 0xb},
    {0x8, 0xc},   {0x8, 0xd},   {0x8, 0xe},   {0x8, 0xf},   {0x9, 0x10},  {0xb, 0x12},
    {0xc, 0x13},  {0xd, 0x14},  {0xe, 0x15},  {0xf, 0x16},  {0x10, 0x17}, {0x11, 0x18},
    {0x12, 0x19}, {0x13, 0x1a}, {0x14, 0x1b}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d},
    {0x17, 0x1e}, {0xa, 0x11},  {0x18, 0x1f}, {0x19, 0x21},
};

// NON_MATCHING: same logic as the original, but the icon kind table is placed at a different
// address in this build and the spill of the marker kind is scheduled differently.
void MapMarkerHeroDungeon::setData(MapMarkerData* data) {
    const s32 kind = data->mKind;
    if (kind != mKind) {
        mFlags |= 0x4000;
        mKind = kind;
    }

    mIconKind = sMarkerIconKinds[sead::Mathi::clamp(data->mKind, 0, 0x2d)][0];
    mIconType = sMarkerIconKinds[sead::Mathi::clamp(data->mKind, 0, 0x2d)][1];

    setPos(data->mPos);

    mFlags = data->mMessageKey ? (mFlags | 0x800) : (mFlags & ~0x800u);

    mData = data;
    parseDungeonName();
}

// NON_MATCHING: same logic as the original, but the flag prefixes are placed at different
// addresses in this build, so the page references and the register allocation differ.
void MapMarkerHeroDungeon::parseDungeonName() {
    if (mData) {
        const char* flag_name = mData->mFlagName;
        if (flag_name && flag_name[0] != '\0') {
            const sead::SafeString name{flag_name};
            if (name.calcLength() > sLocationPrefix.calcLength()) {
                const s32 pos = name.rfindIndex(sLocationPrefix);
                if (pos >= 0) {
                    mName = name.getPart(pos + sLocationPrefix.calcLength());

                    const sead::SafeString number = mName.getPart(sDungeonPrefix.calcLength());
                    if (!sead::StringUtil::tryParseS32(&mDungeonNum, number,
                                                       sead::StringUtil::CardinalNumber::Base10))
                        mDungeonNum = -1;

                    resolveFlagHandles();
                    return;
                }
            }
        }
    }

    mName = sead::SafeString();
    mDungeonNum = -1;
    mOpenFlag = ksys::gdt::InvalidHandle;
    mClearFlag = ksys::gdt::InvalidHandle;
    mTreasureFlag = ksys::gdt::InvalidHandle;
}

// NON_MATCHING: same logic as the original, but the flag prefixes are placed at different
// addresses in this build, so the page references and the register allocation differ.
void MapMarkerHeroDungeon::resolveFlagHandles() {
    if (mData && mData->mFlagName && mData->mFlagName[0] != '\0')
        mData->mFlagHandle = ksys::gdt::Manager::instance()->getS32Handle(mData->mFlagName);

    if (mName.cstr()[0] != '\0') {
        const sead::FormatFixedSafeString<64> openFlag("%s%s", sOpenPrefix.cstr(), mName.cstr());
        mOpenFlag = ksys::gdt::Manager::instance()->getBoolHandle(openFlag);

        const sead::FormatFixedSafeString<64> clearFlag("%s%s", sClearPrefix.cstr(), mName.cstr());
        mClearFlag = ksys::gdt::Manager::instance()->getBoolHandle(clearFlag);

        const sead::FormatFixedSafeString<64> treasureFlag("%s%s", sCompleteTreasurePrefix.cstr(),
                                                           mName.cstr());
        mTreasureFlag = ksys::gdt::Manager::instance()->getBoolHandle(treasureFlag);
    }
}

void MapMarkerHeroDungeon::clearStateFlags() {
    if (!(mFlags & 0x8))
        mFlags &= ~0x7566u;
    mFlags &= ~0x150008u;
}

void MapMarkerHeroDungeon::updateVisibility() {
    if (!mData)
        return;

    const s32 visibility = mData->mVisibility;
    mAreaVisibility = visibility;
    mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
    setVisible((mFlags >> 15) & 1);
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

void MapMarkerHeroDungeon::updateVisibilityOnFlagChange() {
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

void MapMarkerHeroDungeon::applyFlag200State() {
    if (!(mFlags & 0x1))
        return;
    setFlag200AndQueueChange((mFlags >> 17) & 1);
}

bool MapMarkerHeroDungeon::isDungeonEntered() const {
    return ksys::gdt::isDungeonEntered(mName, false);
}

void MapMarkerHeroDungeon::initFlagStates() {
    mFlags &= ~0x10000u;

    if (mData) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
        setVisible((mFlags >> 15) & 1);
        mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }

    mFlags &= ~0x140000u;

    if (mOpenFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mOpenFlag);
        mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
    }
    if (mClearFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mClearFlag);
        mFlags = value ? (mFlags | 0x80000) : (mFlags & ~0x80000u);
    }
    if (mTreasureFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mTreasureFlag);
        mFlags = value ? (mFlags | 0x200000) : (mFlags & ~0x200000u);
    }
}

// NON_MATCHING: same logic as the original, but the manager lookup is hoisted and the guarded
// flag updates are merged into conditional selects instead of separate branches.
void MapMarkerHeroDungeon::updateFlagStates() {
    auto* mgr = ksys::gdt::Manager::instance();

    if (mData && mgr->getParam().get().getBuffer()->hasCopiedS32Flags()) {
        const s32 visibility = mData->mVisibility;
        const bool changed = (visibility > 0) != ((mFlags >> 15) & 1);
        mAreaVisibility = visibility;
        mFlags = changed ? (mFlags | 0x10000) : (mFlags & ~0x10000u);
        if (mFlags & 0x10000)
            mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
    }

    if (mgr->getParam().get().getBuffer()->hasCopiedBoolFlags()) {
        if (mOpenFlag != ksys::gdt::InvalidHandle) {
            const bool value = ksys::gdt::getFlagGenericBool(mOpenFlag);
            const bool changed = value != ((mFlags >> 17) & 1);
            mFlags = changed ? (mFlags | 0x40000) : (mFlags & ~0x40000u);
            if (mFlags & 0x40000)
                mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
        }
        if (mClearFlag != ksys::gdt::InvalidHandle) {
            const bool value = ksys::gdt::getFlagGenericBool(mClearFlag);
            const bool changed = value != ((mFlags >> 19) & 1);
            mFlags = changed ? (mFlags | 0x100000) : (mFlags & ~0x100000u);
            if (mFlags & 0x100000)
                mFlags = value ? (mFlags | 0x80000) : (mFlags & ~0x80000u);
        }
        if (mTreasureFlag != ksys::gdt::InvalidHandle) {
            const bool value = ksys::gdt::getFlagGenericBool(mTreasureFlag);
            mFlags = value ? (mFlags | 0x200000) : (mFlags & ~0x200000u);
        }
    }
}

}  // namespace uking::ui
