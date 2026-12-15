#include "Game/UI/uiPaAppPictureBookInfo.h"

#include <basis/seadNew.h>
#include <cstring>

#include "Game/Cooking/cookManager.h"
#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::ui {

sead::SafeString sPictureBookMessageSet("LayoutMsg/AppPictureBook_00");
sead::SafeString sPictureBookRequester("AppPictureBook_00Screen");
sead::SafeString sNameWidget("T_Name_00");
sead::SafeString sPhotoInfoWidget("T_PhotoInfo_00");
sead::SafeString sSubTextAWidget("T_SubTextA_00");
sead::SafeString sSubTextBWidget("T_SubTextB_00");
sead::SafeString sSubTextCWidget("T_SubTextC_00");
sead::SafeString sSubTextDWidget("T_SubTextD_00");
sead::SafeString sSubTextEWidget("T_SubTextE_00");
sead::SafeString sSubTextFWidget("T_SubTextF_00");
sead::SafeString sParamWidget("T_Param_00");
sead::SafeString sSubTitleAWidget("T_SubTitleA_00");
sead::SafeString sSubTitleFWidget("T_SubTitleF_00");
sead::SafeString sWeaponShieldType("WeaponShield");
sead::SafeString sWeaponBowType("WeaponBow");
sead::SafeString sBulletType("Bullet");

s32 sNumEntries;
s32 sSubTextModeBoundary;
s32 sEntryActorIndexByCategory[500];
sead::FixedSafeString<64> sEntryNames[500];

nn::ui2d::TextureInfo sDefaultTextureInfo;

namespace {

PictureLoader* sPictureLoaderBuffer[75];

/// findAlignPaneByNameMaybe returns a Pane-derived type that has an extra flag byte past the fields
/// modelled for nn::ui2d::Pane; only that flag is touched by the decompiled code.
u8& alignPaneEnabled(nn::ui2d::Pane* pane) {
    return reinterpret_cast<u8*>(pane)[0xe1];
}

}  // namespace

sead::PtrArray<PictureLoader> sPictureLoaders(75, sPictureLoaderBuffer);

PaAppPictureBookInfo::~PaAppPictureBookInfo() = default;

// NON_MATCHING: sPictureLoaders is hidden (the original symbol is not exported), so the compiler
// computes its address directly, whereas the original loads it through the GOT; the rest of init is
// identical.
void PaAppPictureBookInfo::init(sead::Heap* heap) {
    mPictureLoader.initPane(heap, mLayout, sead::SafeString("P_Capture_00"));
    mPictureLoader.initAnimator(mLayout, sead::SafeString("PicLoad"));
    sPictureLoaders.pushBack(&mPictureLoader);

    if (!mLayout)
        return;

    mSensorAnim = mLayout->tryCreateAnimatorAuto("Sensor", false);
    mTypeAnim = mLayout->tryCreateAnimatorAuto("Type", false);

    for (s32 i = 0; i < 15; i++) {
        sead::FormatFixedSafeString<64> name("Pa_Item_%02d", i);
        mItemLayouts[i] = mLayout->findPartsLayout(name.cstr());
        if (mItemLayouts[i]) {
            nn::ui2d::Pane* pane = mItemLayouts[i]->GetPane()->FindPaneByName("P_Capture_00", true);
            if (pane) {
                mItemMaterials[i] = pane->GetMaterial();
                eui::SetTextureInfoFromTexMap(&sDefaultTextureInfo,
                                              *materialTexMap(mItemMaterials[i]));
            }
        }
        mItemHandles[i] = new (heap) ksys::res::Handle;
    }

    mRecoverLayout = mLayout->findPartsLayout("Pa_Recover_00");
    mRecoverGauge = findControlByLayoutTyped(getScreen(), mRecoverLayout);
    if (mRecoverGauge)
        mRecoverGauge->setTracingEnabled(false);

    mAlignPane = findAlignPaneByNameMaybe(mLayout, "N_Align_03");

    mParam1Layout = mLayout->findPartsLayout("Pa_Param_01");
    if (mParam1Layout) {
        eui::LayoutEx* icon_layout = mParam1Layout->findPartsLayout("Pa_SpIcon_00");
        if (icon_layout)
            mParam1Anim = icon_layout->tryCreateAnimatorAuto("TexPattern", true);
    }

    mParam0Layout = mLayout->findPartsLayout("Pa_Param_00");
    if (mParam0Layout) {
        nn::ui2d::Pane* pane = mParam0Layout->GetPane()->FindPaneByName("P_ArrowS_01", true);
        if (pane)
            pane->Hide();
        mParam0Anim = mParam0Layout->tryCreateAnimatorAuto("TexPattern", true);
    }
}

void PaAppPictureBookInfo::finalize() {
    for (s32 i = 0; i < 15; i++) {
        if (mItemHandles[i]) {
            mItemHandles[i]->requestUnload();
            delete mItemHandles[i];
            mItemHandles[i] = nullptr;
        }
    }
}

// NON_MATCHING: the compiler tests the success flag with an extra inversion and keeps the
// SafeString vtable temporary in a different callee-saved register; every call, state transition
// and field update is identical.
void PaAppPictureBookInfo::update() {
    mPictureLoader.update();

    for (s32 i = 0; i < 15; i++) {
        if (!mItemRegistered[i])
            continue;
        if (!mItemHandles[i])
            continue;

        if (mItemHandles[i]->requestedLoad() && mItemHandles[i]->isReadyOrNeedsParse()) {
            mItemHandles[i]->parseResource(nullptr);
            continue;
        }

        if (!mItemHandles[i]->hasParsedResource())
            continue;

        sead::DirectResource* res = mItemHandles[i]->getResource();
        const bool success = mItemHandles[i]->isSuccess();
        if (!res || !success) {
            if (mItemHandles[i]->checkLoadStatus() &&
                mItemHandles[i]->getStatus() == ksys::res::Handle::Status::LoadFailed) {
                mItemHandles[i]->requestUnload();

                ksys::res::LoadRequest request;
                request.mRequester = "uiAppPictureBook_00Screen";
                mItemHandles[i]->requestLoad("UI/StockItem/NoImage.bitemico", &request, nullptr);
            }
        } else {
            if (sead::IsDerivedFrom<ksys::res::Resource>(res) && mItemMaterials[i]) {
                materialTexMap(mItemMaterials[i])->mTexture =
                    &reinterpret_cast<PickUpWinIconResource*>(res)->mTextureInfo;
            }
            mItemRegistered[i] = false;
        }
    }
}

// NON_MATCHING: the compiler keeps the sensor target in a different callee-saved register, uses a
// smaller frame and folds fewer address computations; the string comparison and the animator
// update are identical.
void PaAppPictureBookInfo::refresh() {
    const char* sensor_target;
    ksys::gdt::getFlag_ActorName_SeakSensor_Slot0(&sensor_target, false);

    s32 index = getIndexInList();
    eui::Animator* animator = mSensorAnim;
    if (!animator)
        return;

    index = static_cast<u32>(index) < 500u ? index : 0;
    s32 entry_index = sEntryActorIndexByCategory[index];
    entry_index = static_cast<u32>(entry_index) < 500u ? entry_index : 0;

    f32 frame = 1.0f;
    if (sEntryNames[entry_index] != sensor_target)
        frame = 0.0f;
    animator->Stop(frame);
}

void PaAppPictureBookInfo::releaseContent() {
    mPictureLoader.requestUnload();

    for (s32 i = 0; i < 15; i++) {
        if (mItemMaterials[i])
            materialTexMap(mItemMaterials[i])->mTexture = &sDefaultTextureInfo;
        if (mItemHandles[i] && mItemHandles[i]->requestedLoad())
            mItemHandles[i]->requestUnload();
    }

    memset(mItemRegistered, 0, sizeof(mItemRegistered));
}

// NON_MATCHING: the compiler recomputes the base address of each widget-name string instead of
// keeping one base, swaps the stack slots of the message and format-string temporaries and uses a
// different frame layout; the messages and widget updates are identical.
void PaAppPictureBookInfo::clearDropsInfo() {
    {
        eui::MessageString message;
        getMessage(sPictureBookMessageSet, sead::FormatFixedSafeString<16>("%04d", 10), message);
        setWidgetString_0(mLayout, sSubTextCWidget, message);
    }

    for (s32 i = 0; i < 15; i++) {
        if (mItemMaterials[i])
            materialTexMap(mItemMaterials[i])->mTexture = &sDefaultTextureInfo;
        if (mItemLayouts[i]) {
            if (mItemHandles[i] && mItemHandles[i]->requestedLoad())
                mItemHandles[i]->requestUnload();
            mItemLayouts[i]->GetPane()->Hide();
        }
    }
}

// NON_MATCHING: the compiler swaps the stack slots of the message and format-string temporaries,
// recomputes the base address of each widget-name string instead of keeping one base and uses a
// larger frame; the switch, messages and animator frames are identical.
void PaAppPictureBookInfo::setPictureBookEntrySubText(s32 mode) {
    setWidgetString(mLayout, sSubTextFWidget, sead::SafeString::cEmptyString);
    setWidgetString(mLayout, sSubTextDWidget, sead::SafeString::cEmptyString);

    if (!mTypeAnim)
        return;

    s32 sub_title_a_id;
    s32 sub_title_f_id;
    switch (mode) {
    case 0:
        mTypeAnim->Stop(0.0f);
        sub_title_a_id = 0;
        sub_title_f_id = -1;
        break;
    case 1:
        mTypeAnim->Stop(0.0f);
        sub_title_a_id = 1;
        sub_title_f_id = -1;
        break;
    case 2:
        mTypeAnim->Stop(2.0f);
        sub_title_a_id = 0;
        sub_title_f_id = 4;
        break;
    case 3:
        mTypeAnim->Stop(2.0f);
        sub_title_a_id = 1;
        sub_title_f_id = 4;
        break;
    case 4:
        mTypeAnim->Stop(3.0f);
        sub_title_a_id = 1;
        sub_title_f_id = 2;
        break;
    case 5:
        mTypeAnim->Stop(3.0f);
        sub_title_a_id = 1;
        sub_title_f_id = 3;
        break;
    default:
        sub_title_a_id = 0;
        sub_title_f_id = -1;
        break;
    }

    {
        eui::MessageString message;
        getMessage(sPictureBookMessageSet, sead::FormatFixedSafeString<16>("%04d", sub_title_a_id),
                   message);
        setWidgetString_0(mLayout, sSubTitleAWidget, message);
    }

    if (sub_title_f_id != -1) {
        eui::MessageString message;
        getMessage(sPictureBookMessageSet, sead::FormatFixedSafeString<16>("%04d", sub_title_f_id),
                   message);
        setWidgetString_0(mLayout, sSubTitleFWidget, message);
    }
}

// NON_MATCHING: the compiler recomputes the base address of each weapon-type string instead of
// keeping one base, uses a smaller frame and allocates the profile/category locals differently;
// the weapon-type branches, messages, power values and animator frames are identical.
void PaAppPictureBookInfo::setWeaponPowerInfo(const char* actor_name) {
    setWidgetString(mLayout, sSubTextFWidget, sead::SafeString::cEmptyString);

    auto* info = ksys::act::InfoData::instance();
    const char* category;
    s32 power;
    f32 frame;

    if (!info->getActorProfile(&category, actor_name)) {
        power = 0;
        frame = 0.0f;
    } else if (sBulletType == category) {
        setPictureBookEntrySubText(5);
        mParam0Layout->GetPane()->Hide();

        sead::FormatFixedSafeString<64> message_set("ActorType/%s", sBulletType.cstr());
        sead::FormatFixedSafeString<128> id("%s_Spec", actor_name);

        eui::MessageString message;
        if (getMessage(message_set, id, message) == 0)
            setWidgetString_0(mLayout, sSubTextFWidget, message);
        return;
    } else if (sWeaponShieldType == category) {
        power = getWeaponCommonGuardPower(info, actor_name);
        frame = 2.0f;
    } else {
        if (sWeaponBowType == category)
            frame = 1.0f;
        else
            frame = 0.0f;
        power = getAttackPower(info, actor_name);
    }

    setPictureBookEntrySubText(4);
    mParam0Anim->Stop(frame);

    sead::FormatFixedSafeString<5> power_text("%d", power);
    if (isOneHitObliteratorActorName(actor_name))
        power_text.copy("∞");

    setWidgetString(mParam0Layout, "T_OldNum_00", power_text);
    mParam0Layout->GetPane()->Show();
}

// NON_MATCHING: the compiler keeps the InfoData singleton in a different callee-saved register,
// recomputes the global base addresses, swaps the stack slots of the message and format-string
// temporaries and uses a different frame layout; the gauge, message and bonus updates are
// identical.
void PaAppPictureBookInfo::setPictureBookItemRecoverInfo(const char* actor_name) {
    auto* info = ksys::act::InfoData::instance();
    s32 mode;
    if (info->hasTag(actor_name, 0x24cd75fe))
        mode = 2;
    else
        mode = 3;
    setPictureBookEntrySubText(mode);

    if (!info)
        return;

    al::ByamlIter iter;
    info->getActorIter(&iter, actor_name, true);

    s32 hit_point_recover = 0;
    bool has_hit_point_recover = false;
    if (info->hasTag(iter, 0x14185415)) {
        iter.tryGetIntByKey(&hit_point_recover, "cureItemHitPointRecover");
        has_hit_point_recover = hit_point_recover >= 1;
    }

    if (has_hit_point_recover) {
        if (mRecoverLayout)
            mRecoverLayout->GetPane()->Show();

        f32 percent = 0.0f;
        calcGaugePercent(static_cast<f32>(hit_point_recover), 120.0f, &percent);
        if (mRecoverGauge) {
            mRecoverGauge->setGaugeValue(percent);
            mRecoverGauge->setTracingValue(percent);
        }
        setWidgetString(mLayout, sSubTextEWidget, sead::SafeString::cEmptyString);
    } else {
        if (mRecoverLayout)
            mRecoverLayout->GetPane()->Hide();

        eui::MessageString message;
        sead::FormatFixedSafeString<16> id("%04d", 11);
        getMessage(sPictureBookMessageSet, id, message);
        setWidgetString_0(mLayout, sSubTextEWidget, message);
    }

    if (mAlignPane)
        alignPaneEnabled(mAlignPane) = 1;

    s32 effect_level = 0;
    if (iter.tryGetIntByKey(&effect_level, "cureItemEffectLevel") && effect_level >= 1) {
        const char* effect_type = nullptr;
        if (iter.tryGetStringByKey(&effect_type, "cureItemEffectType")) {
            CookEffectId effect_id = CookingMgr::instance()->getCookEffectIdByName(effect_type);
            if (effect_id != CookEffectId::None) {
                mParam1Layout->GetPane()->Show();
                mParam1Layout->startAnimOpenImpl_(true, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                  true);

                f32 frame = 0.0f;
                getBonusIconFrame(static_cast<s32>(effect_id), &frame);
                mParam1Anim->Stop(frame);

                eui::MessageString name;
                getBonusName(static_cast<s32>(effect_id), name);
                setWidgetString_0(mParam1Layout, sParamWidget, name);
                return;
            }
        }
    }

    eui::MessageString message;
    sead::FormatFixedSafeString<16> id("%04d", 12);
    getMessage(sPictureBookMessageSet, id, message);
    setWidgetString_0(mLayout, sSubTextDWidget, message);
    setWidgetString(mParam1Layout, sParamWidget, sead::SafeString::cEmptyString);
    mParam1Layout->GetPane()->Hide();
}

// NON_MATCHING: the compiler inlines MapAppDataMgr::getSheikSensorSearchMode() (the original calls
// the out-of-line getter), compiles the entry-index clamp and the sub-text mode selection to
// conditional moves instead of branches, and lays the locals out differently; all calls and state
// updates are identical.
void PaAppPictureBookInfo::onEnterView() {
    mPictureLoader.requestUnload();

    for (s32 i = 0; i < 15; i++) {
        if (mItemMaterials[i])
            materialTexMap(mItemMaterials[i])->mTexture = &sDefaultTextureInfo;
        if (mItemHandles[i] && mItemHandles[i]->requestedLoad())
            mItemHandles[i]->requestUnload();
    }

    memset(mItemRegistered, 0, sizeof(mItemRegistered));

    s32 index = getIndexInList();
    if (index >= sNumEntries)
        return;

    index = static_cast<u32>(index) < 500u ? index : 0;
    s32 entry_index = sEntryActorIndexByCategory[index];
    entry_index = static_cast<u32>(entry_index) < 500u ? entry_index : 0;

    if (mLayout) {
        sead::FormatFixedSafeString<8> number("%03d", entry_index + 1);
        setWidgetString(mLayout, sPhotoInfoWidget, number);
    }

    const char* entry_name = sEntryNames[entry_index].cstr();

    clearDropsInfo();

    auto* info = ksys::act::InfoData::instance();
    if (info->hasTag(entry_name, 0x2755f107)) {
        setWeaponPowerInfo(entry_name);
    } else if (info->hasTag(entry_name, 0xe13449bf)) {
        setPictureBookItemRecoverInfo(entry_name);
    } else {
        s32 mode;
        if (entry_index >= sSubTextModeBoundary)
            mode = 1;
        else
            mode = 0;
        setPictureBookEntrySubText(mode);
        setDropsInfo(entry_name);
    }

    if (mLayout) {
        eui::MessageString message;
        if (!getItemNameMessage(entry_name, message))
            setWidgetString_0(mLayout, sNameWidget, message);
        setPictureBookDescription(entry_name);
        setPictureBookLiveSpots(entry_name);
    }

    loadEntryPicture(entry_name);

    if (mSensorAnim) {
        if (MapAppDataMgr::instance()->getSheikSensorSearchMode() == 1) {
            const char* sensor_target;
            ksys::gdt::getFlag_ActorName_SeakSensor_Slot0(&sensor_target, false);

            f32 frame = 0.0f;
            if (sead::SafeString(entry_name) == sensor_target)
                frame = 1.0f;
            mSensorAnim->Stop(frame);
        } else {
            mSensorAnim->StopAtMin();
        }
    }

    if (!ksys::gdt::getFlag_IsGet_Obj_SheikSensorLv2())
        mFlags |= 8;
}

// NON_MATCHING: the compiler lays out the frame and registers differently and computes the grid
// arrangement's rounding division with a different instruction sequence; the special-drop message,
// the drop collection (including the grid arrangement) and the icon loading are identical.
void PaAppPictureBookInfo::setDropsInfo(const char* actor_name) {
    al::ByamlIter iter;
    if (ksys::act::InfoData::instance()->getActorIter(&iter, actor_name, true)) {
        const s32 special_drop = ksys::act::getPictureBookSpecialDrop(iter);
        if (special_drop >= 1) {
            eui::MessageString message;
            sead::FormatFixedSafeString<16> id("%04d", special_drop);
            getMessage(sPictureBookMessageSet, id, message);
            setWidgetString_0(mLayout, sSubTextCWidget, message);
            return;
        }
    }

    DropMaterialList materials;
    materials.count = 0;
    collectDropMaterials(materials, sead::SafeString(actor_name), true);

    if (materials.count == 0) {
        eui::MessageString message;
        sead::FormatFixedSafeString<16> id("%04d", 10);
        getMessage(sPictureBookMessageSet, id, message);
        setWidgetString_0(mLayout, sSubTextCWidget, message);
        return;
    }

    // The collected drops are laid out in a five column grid; move them into the slots that the
    // item widgets use. Entries that are not moved keep their position.
    s32 display_count = materials.count;
    auto move_material = [&materials](s32 dst, s32 src) {
        if (static_cast<u32>(dst) >= 15u)
            dst = 0;
        if (static_cast<u32>(src) >= 15u)
            src = 0;
        materials.names[dst] = materials.names[src];
        materials.names[src].clear();
    };

    {
        const s32 rows = (materials.count + 3) / 4;
        if ((rows & ~1) == 2) {
            const s32 per_row = materials.count / rows;
            const s32 remainder = materials.count - per_row * rows;
            s32 col = per_row;
            s32 row = rows - 1;
            s32 src = materials.count;
            display_count = materials.count;

            while (true) {
                const s32 row_slots = row * 5;
                const s32 next_col = col - 1;
                move_material(next_col + row_slots, src - 1);
                --src;

                s32 new_col;
                if (remainder < 1) {
                    if (next_col != 0) {
                        new_col = next_col;
                    } else {
                        new_col = per_row;
                        if (--row == 0)
                            break;
                    }
                } else {
                    if (next_col != 0) {
                        new_col = next_col;
                    } else {
                        if (row - 1 == 0)
                            break;
                        new_col = row > remainder ? per_row : per_row + 1;
                        --row;
                    }
                }

                const s32 slot = row_slots + col;
                col = new_col;
                if (slot > display_count)
                    display_count = slot;
                if (src <= 0)
                    break;
            }
        }
    }

    setWidgetString(mLayout, sSubTextCWidget, sead::SafeString::cEmptyString);

    for (s32 i = 0; i < display_count && i <= 14; i++) {
        if (materials.names[i].cstr()[0] == '\0')
            continue;
        if (!mItemLayouts[i])
            continue;

        mItemLayouts[i]->GetPane()->Show();

        eui::MessageString name;
        if (getItemNameMessage(materials.names[i], name) == 0)
            setWidgetString_0(mItemLayouts[i], sNameWidget, name);
        else
            setWidgetString(mItemLayouts[i], sNameWidget, sead::SafeString::cEmptyString);

        if (mItemHandles[i]) {
            if (mItemHandles[i]->requestedLoad())
                mItemHandles[i]->requestUnload();

            sead::FixedSafeString<128> path;
            makeItemIconPath(materials.names[i], &path, -1);

            ksys::res::LoadRequest request;
            request.mRequester = "uiAppPictureBook_00Screen";
            mItemHandles[i]->requestLoad(path, &request, nullptr);
            mItemRegistered[i] = true;
        }
    }
}

// NON_MATCHING: the compiler references the sub-text widget through the page base instead of the
// shared picture-book data base; the messages and the widget update are identical.
void PaAppPictureBookInfo::setPictureBookDescription(const char* actor_name) {
    const char* category;
    ksys::act::InfoData::instance()->getActorProfile(&category, actor_name);

    sead::FormatFixedSafeString<64> message_set("ActorType/%s", category);
    sead::FormatFixedSafeString<128> id("%s_PictureBook", actor_name);

    eui::MessageString message;
    if (getMessage(message_set, id, message) == 0)
        setWidgetString_0(mLayout, sSubTextBWidget, message);
}

// NON_MATCHING: the compiler uses a different frame layout and register allocation and anchors the
// globals differently; the live spot/home area lookup, the tag stripping and the widget update are
// identical.
void PaAppPictureBookInfo::setPictureBookLiveSpots(const char* actor_name) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return;

    s32 live_spot1 = -1;
    s32 live_spot2 = -1;
    bool has_live_spots = false;
    al::ByamlIter iter;
    if (info->getActorIter(&iter, actor_name, true)) {
        live_spot1 = ksys::act::getPictureBookLiveSpot1(iter);
        if (live_spot1 >= 1) {
            live_spot2 = ksys::act::getPictureBookLiveSpot2(iter);
            has_live_spots = true;
        }
    }

    ksys::act::InfoData::HomeAreas home_areas;
    info->getHomeAreas(actor_name, home_areas);

    sead::WFixedSafeString<128> text;
    for (s32 i = 0; i < 2; i++) {
        eui::MessageString message;
        s32 result;
        if (has_live_spots) {
            const s32 spot = i == 0 ? live_spot1 : live_spot2;
            if (spot < 1)
                continue;
            sead::FormatFixedSafeString<16> id("%04d", spot);
            result = getMessage(sPictureBookMessageSet, id, message);
        } else {
            sead::FormatFixedSafeString<64> area(home_areas.names[i]);
            result = getMapAreaLocationString(area, message);
        }

        if (result != 0)
            continue;

        sead::WFixedSafeString<64> stripped;
        message.tryMakeTagStrippedString(&stripped);
        text.append(stripped);

        if (i == 0) {
            sead::WSafeString line_break(u"\n");
            text.append(line_break);
        }
    }

    eui::MessageString message(text.calcLength(), text.cstr());
    setWidgetString_0(mLayout, sSubTextAWidget, message);
}

// NON_MATCHING: the compiler encodes the SaveSystem singleton and the requester global through
// different GOT entries/anchors; the path lookup and the load request are identical.
void PaAppPictureBookInfo::loadEntryPicture(const char* actor_name) {
    sead::FixedSafeString<128> path;
    sead::FixedSafeString<128> name;

    auto* save_system = SaveSystem::instance();
    if (save_system->getPictureBookPicturePath(&path, &name, sead::SafeString(actor_name)) < 1)
        name.format("UI/PictureBook/%s.jpg", actor_name);

    PictureLoader::LoadArg arg;
    arg.mPath = path;
    arg.mName = name;
    arg.mSuffix = sPictureBookRequester;
    arg.mDecodeParam = 1;
    arg.mTextureSlot = 1;
    mPictureLoader.requestLoad(arg);
}

// onLeaveView is byte-for-byte identical to releaseContent.
void PaAppPictureBookInfo::onLeaveView() {
    mPictureLoader.requestUnload();

    for (s32 i = 0; i < 15; i++) {
        if (mItemMaterials[i])
            materialTexMap(mItemMaterials[i])->mTexture = &sDefaultTextureInfo;
        if (mItemHandles[i] && mItemHandles[i]->requestedLoad())
            mItemHandles[i]->requestUnload();
    }

    memset(mItemRegistered, 0, sizeof(mItemRegistered));
}

// NON_MATCHING: the compiler computes the address of sNumEntries and the entry-index array
// individually instead of anchoring them to the shared picture-book data base, so the page offsets
// differ; the clamp and the flag write are identical.
void PaAppPictureBookInfo::onButtonOnStart() {
    s32 index = getIndexInList();
    if (index >= sNumEntries)
        return;

    index = static_cast<u32>(index) < 500u ? index : 0;
    s32 entry_index = sEntryActorIndexByCategory[index];
    entry_index = static_cast<u32>(entry_index) < 500u ? entry_index : 0;

    sead::FormatFixedSafeString<128> key("IsNewPictureBook_%s", sEntryNames[entry_index].cstr());
    ksys::gdt::setBoolByKey(false, key, false);
}

}  // namespace uking::ui
