#include "Game/UI/uiMapMarkerLabo.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ui {

// MapMarker::~MapMarker() is defined inline in its header, but MapMarkerWithLocation's destructor
// is emitted out of line in uiMapMarker.cpp. Defining it inline here as well lets the compiler
// inline it into the destructor below, reproducing the original's inlined base-destructor body.
inline MapMarkerWithLocation::~MapMarkerWithLocation() {
    mLocationIconEntry = nullptr;
    mData = nullptr;
    mAreaVisibility = 0;
}

// NON_MATCHING: same resets as the original, but the default positions are copied element-wise
// and the inlined base destructor is scheduled differently.
MapMarkerLabo::~MapMarkerLabo() {
    mName = sead::SafeString();
    mFlagHandle = ksys::gdt::InvalidHandle;
}

// Prefix of the flag name the location name is extracted from.
static sead::SafeString sLocationPrefix{"Location_"};
// Prefix used to build the visibility flag name from the location name.
static sead::SafeString sOpenPrefix{"Open_"};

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
void MapMarkerLabo::setData(MapMarkerData* data) {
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
    parseLocationName();
}

// NON_MATCHING: same logic as the original, but the prefix SafeString is placed at a different
// address in this build, so the page references and the register allocation differ.
void MapMarkerLabo::parseLocationName() {
    if (mData && mData->mFlagName) {
        const sead::SafeString name{mData->mFlagName};
        if (!name.isEmpty()) {
            if (sLocationPrefix.calcLength() < name.calcLength()) {
                const s32 pos = name.rfindIndex(sLocationPrefix);
                if (pos >= 0) {
                    mName = name.getPart(pos + sLocationPrefix.calcLength());
                    resolveFlagHandles();
                    return;
                }
            }
        }
    }

    mName = sead::SafeString();
    mFlagHandle = ksys::gdt::InvalidHandle;
}

// NON_MATCHING: same logic as the original, but the flag prefixes are placed at different
// addresses in this build, so the page references and the register allocation differ.
void MapMarkerLabo::resolveFlagHandles() {
    auto* mgr = ksys::gdt::Manager::instance();

    if (mData && mData->mFlagName && mData->mFlagName[0] != '\0')
        mData->mFlagHandle = mgr->getS32Handle(mData->mFlagName);

    if (mName.cstr()[0] != '\0') {
        const sead::FormatFixedSafeString<64> flag("%s%s", sOpenPrefix.cstr(), mName.cstr());
        mFlagHandle = mgr->getBoolHandle(flag);
    }
}

void MapMarkerLabo::clearStateFlags() {
    if (!(mFlags & 0x8))
        mFlags &= ~0x7566u;
    mFlags &= ~0x50008u;
}

void MapMarkerLabo::initFlagStates() {
    mFlags &= ~0x10000u;

    if (mData) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
        setVisible((mFlags >> 15) & 1);
        mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }

    mFlags &= ~0x40000u;

    if (mFlagHandle != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mFlagHandle);
        mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
    }
}

// NON_MATCHING: same logic as the original, but the manager lookup is hoisted and the guarded
// flag updates are merged into conditional selects instead of separate branches.
void MapMarkerLabo::updateFlagStates() {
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
        if (mFlagHandle != ksys::gdt::InvalidHandle) {
            const bool value = ksys::gdt::getFlagGenericBool(mFlagHandle);
            const bool changed = value != ((mFlags >> 18) & 1);
            mFlags = changed ? (mFlags | 0x40000) : (mFlags & ~0x40000u);
            if (mFlags & 0x40000) {
                if (value)
                    mFlags |= 0x20000;
                else
                    mFlags &= ~0x20000u;
            }
        }
    }
}

void MapMarkerLabo::applyFlag200State() {
    if (!(mFlags & 0x1))
        return;
    setFlag200AndQueueChange((mFlags >> 17) & 1);
}

}  // namespace uking::ui
