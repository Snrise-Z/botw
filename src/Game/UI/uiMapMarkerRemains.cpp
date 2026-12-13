#include "Game/UI/uiMapMarkerRemains.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ui {

// Prefix of the flag name the location name is extracted from.
static sead::SafeString sLocationPrefix{"Location_"};
// Prefix used to build the enter flag name from the location name.
static sead::SafeString sEnterPrefix{"Enter_"};
// Prefix used to build the clear flag name from the location name.
static sead::SafeString sClearPrefix{"Clear_"};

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

void MapMarkerRemains::clearStateFlags() {
    if (!(mFlags & 0x8))
        mFlags &= ~0x7566u;
    mFlags &= ~0x150008u;
}

// NON_MATCHING: the icon table lookup and the spill of the marker kind are scheduled
// differently.
void MapMarkerRemains::setData(MapMarkerData* data) {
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

    mVisibleWhenCleared = false;
    if (data->mWarpStartPosName && data->mWarpStartPosName[0] != '\0' &&
        sead::SafeString(data->mWarpStartPosName).findIndex("Clear") != -1)
        mVisibleWhenCleared = true;
}

// NON_MATCHING: the flag prefix strings are placed at different addresses, so the inlined
// string search and the page references differ.
void MapMarkerRemains::parseLocationName() {
    if (mData) {
        const char* flag_name = mData->mFlagName;
        if (flag_name && flag_name[0] != '\0') {
            const sead::SafeString name{flag_name};
            if (name.calcLength() > sLocationPrefix.calcLength()) {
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
}

// NON_MATCHING: the flag prefix strings are placed at different addresses, so the page
// references and the register allocation differ.
void MapMarkerRemains::resolveFlagHandles() {
    if (mData && mData->mFlagName && mData->mFlagName[0] != '\0')
        mData->mFlagHandle = ksys::gdt::Manager::instance()->getS32Handle(mData->mFlagName);

    if (mName.isEmpty())
        return;

    const sead::FormatFixedSafeString<64> enterFlag("%s%s", sEnterPrefix.cstr(), mName.cstr());
    mEnterFlag = ksys::gdt::Manager::instance()->getBoolHandle(enterFlag);

    const sead::FormatFixedSafeString<64> clearFlag("%s%s", sClearPrefix.cstr(), mName.cstr());
    mClearFlag = ksys::gdt::Manager::instance()->getBoolHandle(clearFlag);
}

void MapMarkerRemains::initFlagStates() {
    mFlags &= ~0x10000u;

    if (mData) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
        setVisible((mFlags >> 15) & 1);
        mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }

    mFlags &= ~0x140000u;

    if (mEnterFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mEnterFlag);
        mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
    }
    if (mClearFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mClearFlag);
        mFlags = value ? (mFlags | 0x80000) : (mFlags & ~0x80000u);
    }
}

void MapMarkerRemains::updateVisibility() {
    if (mData) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
        setVisible((mFlags >> 15) & 1);
        mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }

    if (!(mFlags & 0x10))
        return;

    if (!mVisibleWhenCleared) {
        setVisible(!(mFlags & 0x80000));
        const bool visible = !(mFlags & 0x80000);
        mFlags = visible ? (mFlags | 0x80) : (mFlags & ~0x80u);
    } else {
        setVisible((mFlags & 0x80000) != 0);
        const bool visible = (mFlags & 0x80000) != 0;
        mFlags = visible ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }
}

// NON_MATCHING: the boolean XOR is lowered as a comparison rather than a bitwise combination.
void MapMarkerRemains::updateVisibilityOnFlagChange() {
    mFlags = (mFlags & 0x8000) ? (mFlags | 0x80) : (mFlags & ~0x80u);
    if (!(mFlags & 0x80))
        return;

    const s32 show = (mVisibleWhenCleared == false) ^ ((mFlags & 0x80000) >> 19);
    mFlags = show ? (mFlags | 0x80) : (mFlags & ~0x80u);
}

// NON_MATCHING: the switch vector constants are materialised inline rather than loaded from a
// constant pool, and the setPos arguments are scheduled differently.
void MapMarkerRemains::updatePos() {
    if (!(mFlags & 0x10))
        return;

    if (!mVisibleWhenCleared) {
        if (mProcLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mProcLink, &accessor);
            setPos(accessor.getActorMtx().getTranslation());
        } else if (mData) {
            setPos(mData->mPos);
        }
    } else if (mData) {
        if (mUseWarpNamesFromData) {
            setPos(mData->mPos);
        } else {
            switch (mKind) {
            case 7:
                setPos(sead::Vector3f(-2110.3f, 419.0f, 2625.6f));
                break;
            case 8:
                setPos(sead::Vector3f(2499.4f, 957.7f, -2576.6f));
                break;
            case 9:
                setPos(sead::Vector3f(1325.0f, 300.2f, 1518.9f));
                break;
            case 10:
                setPos(sead::Vector3f(-3653.9f, 583.5f, -1793.5f));
                break;
            }
        }
    }
}

// NON_MATCHING: the switch vector constants are materialised inline rather than loaded from a
// constant pool, and the setPos arguments are scheduled differently.
void MapMarkerRemains::updatePosOnMap() {
    if (!(mFlags & 0x10))
        return;

    if (!mVisibleWhenCleared) {
        if (mProcLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mProcLink, &accessor);
            setPos(accessor.getActorMtx().getTranslation());
        } else if (mData) {
            setPos(mData->mPos);
        }
    } else if (mData) {
        if (mUseWarpNamesFromData) {
            setPos(mData->mPos);
        } else {
            switch (mKind) {
            case 7:
                setPos(sead::Vector3f(-2110.3f, 419.0f, 2625.6f));
                break;
            case 8:
                setPos(sead::Vector3f(2499.4f, 957.7f, -2576.6f));
                break;
            case 9:
                setPos(sead::Vector3f(1325.0f, 300.2f, 1518.9f));
                break;
            case 10:
                setPos(sead::Vector3f(-3653.9f, 583.5f, -1793.5f));
                break;
            }
        }
    }
}

void MapMarkerRemains::applyFlag200State() {
    if (!(mFlags & 0x1))
        return;
    setFlag200AndQueueChange((mFlags >> 17) & 1);
}

// NON_MATCHING: the flag change branches are lowered without branches.
void MapMarkerRemains::updateFlagStates() {
    auto* mgr = ksys::gdt::Manager::instance();

    if (mData && mgr->getParam().get().getBuffer()->hasCopiedS32Flags()) {
        const s32 visibility = mData->mVisibility;
        mAreaVisibility = visibility;
        const s32 changed = (visibility > 0) ^ ((mFlags & 0x8000) >> 15);
        mFlags = changed ? (mFlags | 0x10000) : (mFlags & ~0x10000u);
        if (mFlags & 0x10000)
            mFlags = (visibility > 0) ? (mFlags | 0x8000) : (mFlags & ~0x8000u);
    }

    if (!mgr->getParam().get().getBuffer()->hasCopiedBoolFlags())
        return;

    if (mEnterFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mEnterFlag);
        const s32 changed = value ^ ((mFlags & 0x20000) >> 17);
        mFlags = changed ? (mFlags | 0x40000) : (mFlags & ~0x40000u);
        if (mFlags & 0x40000)
            mFlags = value ? (mFlags | 0x20000) : (mFlags & ~0x20000u);
    }
    if (mClearFlag != ksys::gdt::InvalidHandle) {
        const bool value = ksys::gdt::getFlagGenericBool(mClearFlag);
        const s32 changed = value ^ ((mFlags & 0x80000) >> 19);
        mFlags = changed ? (mFlags | 0x100000) : (mFlags & ~0x100000u);
        if (mFlags & 0x100000)
            mFlags = value ? (mFlags | 0x80000) : (mFlags & ~0x80000u);
    }
}

}  // namespace uking::ui
