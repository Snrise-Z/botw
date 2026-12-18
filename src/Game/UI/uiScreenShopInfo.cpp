#include "Game/UI/uiScreenShopInfo.h"

#include <container/seadSafeArray.h>
#include <gfx/nin/seadGraphicsNvn.h>

#include "Game/UI/uiPaShopItemNamePart.h"
#include "Game/UI/uiPaShopMaterialPart.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiShopInfoSubTextPart.h"
#include "Game/UI/uiUtils.h"
#include "Game/gameItemUtils.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/System/UI/euiControlCreator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiLetterAnimControl.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiTextSearcher.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

namespace uking::ui {

/// The layout resource name of the shop info screen.
static const sead::SafeString sLayoutName("ShopInfo_00");

ScreenShopInfo::ScreenShopInfo() = default;

ScreenShopInfo::~ScreenShopInfo() {
    mMaterialParts.freeBuffer();
}

const char* ScreenShopInfo::getLayoutName_() const {
    return sLayoutName.cstr();
}

ksys::ui::TagProcessor* ScreenShopInfo::doCreateTagProcessor_(sead::Heap* heap) {
    return ksys::ui::ScreenBase::doCreateTagProcessor_(heap);
}

bool ScreenShopInfo::cookEffectMessageTagCallback(void* tag, void* message) {
    auto* info = static_cast<sead::MessageSet<char16_t>::TagInfo*>(tag);
    auto* text = static_cast<eui::MessageString*>(message);

    switch (info->type) {
    case CookEffectTagType_ItemName:
        return getCookEffectItemNameMessageForTag(mCookEffectName, text);
    case CookEffectTagType_Description:
        return getCookEffectDescMessageForTag(mCookEffectName, text);
    default:
        return false;
    }
}

// LIBRARY GAP: nn::ui2d::BuildResultInformation is only forward-declared in the modelled
// nnware headers, so doBuildLayout_ (which needs to construct one on the stack) is postponed.
#if 0
void ScreenShopInfo::doBuildLayout_(const sead::SafeString& name,
                                    nn::ui2d::ResourceAccessor* accessor) {
    eui::ControlCreator creator(mButtonGroup, &eui::Screen::mControlList,
                                &eui::Screen::mAnimControlList);
    nn::ui2d::BuildResultInformation result;
    nn::ui2d::Layout::BuildOption option;
    option.mIsParts = false;

    eui::TextSearcher text_searcher(
        eui::MessageMgr::instance()->getLayoutMessageSet(getLayoutName_()), mTagProcessor);

    mLayout->BuildWithName(&result, sead::GraphicsNvn::instance()->getDevice(), accessor, &creator,
                           &text_searcher, option, name.cstr(), false);

    setCreatorTable(getShopInfoPartsCreatorTable(creator));
}
#endif

void ScreenShopInfo::onUpdate() {
    mIconTextureSlots.updateLoads();
}

void ScreenShopInfo::onCloseEnd() {
    if (mPaHaveNumLayout && mPaHaveNumLayout->mAnimState)
        mPaHaveNumLayout->startAnimCloseImpl_(false, true);
}

void ScreenShopInfo::requestOpen() {}

void ScreenShopInfo::setLayoutType(s32 type) {
    if (mTypeAnimator)
        mTypeAnimator->Stop(static_cast<f32>(static_cast<u32>(type)));
}

void ScreenShopInfo::setAlphaAnim(bool reverse) {
    if (!mAlphaAnimator)
        return;

    if (reverse)
        mAlphaAnimator->StopAtMin();
    else
        mAlphaAnimator->StopAtMax();
}

// NON_MATCHING: the compiler hoists the shared animation-frame load above the direction check;
// the same load, comparison and StopAtMin/StopAtMax calls are emitted.
void ScreenShopInfo::setItemIconByName(const sead::SafeString& name, bool reverse, s32 icon_index) {
    if (name.isEmpty()) {
        mIconTextureSlots.releaseSlot(0);
    } else {
        sead::FixedSafeString<128> path;
        makeItemIconPath(name, &path, icon_index);
        mIconTextureSlots.requestSlotLoad(path, 0);
    }

    if (!mIconStateAnimator)
        return;

    if (reverse) {
        if (mIconStateAnimator->mFrame != 0.0f)
            mIconStateAnimator->StopAtMin();
    } else if (mIconStateAnimator->mFrame != static_cast<f32>(mIconStateAnimator->GetFrameSize())) {
        mIconStateAnimator->StopAtMax();
    }
}

// NON_MATCHING: the compiler hoists the shared animation-frame load above the direction check;
// the same load, comparison and StopAtMin/StopAtMax calls are emitted.
void ScreenShopInfo::setItemIconFromPouchItem(PouchItem* item, bool reverse) {
    if (item) {
        sead::FixedSafeString<128> path;
        makePouchItemIconPath(item, &path);
        mIconTextureSlots.requestSlotLoad(path, 0);
    } else {
        mIconTextureSlots.releaseSlot(0);
    }

    if (!mIconStateAnimator)
        return;

    if (reverse) {
        if (mIconStateAnimator->mFrame != 0.0f)
            mIconStateAnimator->StopAtMin();
    } else {
        if (mIconStateAnimator->mFrame != static_cast<f32>(mIconStateAnimator->GetFrameSize()))
            mIconStateAnimator->StopAtMax();
    }
}

// NON_MATCHING: codegen only. The compiler hoists the parameter animation frame load above the
// direction check and swaps the order of two zero stores; the same calls are emitted.
void ScreenShopInfo::setItemInfoPanel(const sead::SafeString& name, bool equipped) {
    if (!mItemInfoPart)
        return;

    s32 type;
    auto* pause_menu = PauseMenuDataMgr::instance();
    if (pause_menu) {
        type = static_cast<s32>(PauseMenuDataMgr::getType(name));
        if (type == static_cast<s32>(PouchItemType::Food)) {
            mItemInfoPart->setCookName(name);
        } else {
            mItemInfoPart->setItemName(name);
        }
    } else {
        type = -1;
        mItemInfoPart->setItemName(name);
    }

    mCookEffectName.clear();
    mCookEffectId = -1;
    mCookEffectLevel = 1;

    s32 star_num = 0;
    bool reverse = false;
    if (static_cast<u32>(type) <= 3 && type != 2) {
        mItemInfoPart->setWeaponParams(name);
        reverse = true;
    } else if (isPouchItemArmor(static_cast<PouchItemType>(type))) {
        const sead::SafeString* armor_name =
            pause_menu->getEquippedItemName(static_cast<PouchItemType>(type));
        if (armor_name)
            mItemInfoPart->setArmorParams(name, *armor_name, equipped);
        else
            mItemInfoPart->setArmorParams(name, sead::SafeString::cEmptyString, false);

        if (auto* info = ksys::act::InfoData::instance())
            star_num = ksys::act::getArmorStarNum(info, name.cstr());
        reverse = true;
    } else if (static_cast<u32>(type) - 7 <= 1) {
        reverse = mItemInfoPart->setHeartRecoverParams(name);
    } else {
        mItemInfoPart->resetParamDisplay();
    }

    if (mParamAnimator) {
        if (reverse) {
            if (mParamAnimator->mFrame != 0.0f)
                mParamAnimator->StopAtMin();
        } else {
            if (mParamAnimator->mFrame != static_cast<f32>(mParamAnimator->GetFrameSize()))
                mParamAnimator->StopAtMax();
        }
    }

    mStarNumWidget.set(star_num);
}

void ScreenShopInfo::setPouchItemInfoPanel(PouchItem* item) {
    if (!mItemInfoPart)
        return;

    if (!item) {
        mItemInfoPart->resetParamDisplay();
        mStarNumWidget.close();
        return;
    }

    mCookEffectName.clear();
    mCookEffectId = -1;
    mCookEffectLevel = 1;

    if (item->getType() == PouchItemType::Food) {
        auto* data = ksys::act::InfoData::instance();
        CookEffectDisplayInfo info;
        if (data && data->hasTag(item->getName().cstr(), 0x30a3552e)) {
            fillCookEffectDisplayInfo(item, &info);
            mCookEffectName.copy(item->getName());
            mCookEffectId = info.effect_id;
            mCookEffectLevel = info.effect_level;
        } else {
            getCureItemEffectInfo(item->getName(), &info);
        }

        mItemInfoPart->setFoodParams(info);
        if (mParamAnimator && mParamAnimator->mFrame != 0.0f)
            mParamAnimator->StopAtMin();
        mItemInfoPart->setCookName(item->getName());
        mStarNumWidget.close();
        return;
    }

    if (isPouchItemArmor(item->getType()))
        setItemInfoPanel(item->getName(), item->isEquipped());
    else
        setItemInfoPanel(item->getName(), false);
}

void ScreenShopInfo::setArmorUpgradeInfoPanel(PouchItem* item, bool flag) {
    if (!mItemInfoPart)
        return;

    if (!item) {
        mItemInfoPart->resetParamDisplay();
        mStarNumWidget.close();
        return;
    }

    auto* data = ksys::act::InfoData::instance();
    if (!data)
        return;

    al::ByamlIter iter;
    if (!data->getActorIter(&iter, item->getName().cstr(), true))
        return;

    mItemInfoPart->setItemName(item->getName());
    mCookEffectName.clear();
    mCookEffectId = -1;
    mCookEffectLevel = 1;

    sead::FixedSafeString<64> next_rank_name;
    next_rank_name = ksys::act::getArmorNextRankName(iter);

    if (!next_rank_name.isEmpty() && flag)
        mItemInfoPart->setArmorUpgradeParams(next_rank_name, item->getName(), item->isEquipped(),
                                             true);
    else
        mItemInfoPart->setArmorUpgradeParams(item->getName(), sead::SafeString::cEmptyString,
                                             item->isEquipped(), false);

    if (mParamAnimator && mParamAnimator->mFrame != 0.0f)
        mParamAnimator->StopAtMin();

    mStarNumWidget.set(ksys::act::getArmorStarNum(iter));
}

void ScreenShopInfo::updatePanelsForMode(u32 mode, s32 value, s32 state) {
    switch (mode) {
    case 0:
    case 1:
        if (mSubTextPart1) {
            mSubTextPart1->setNumTextAndState(value, state);

            eui::MessageString message;
            if (mode == 0)
                getMessage("LayoutMsg/ShopInfo_00", "0014", message);
            else
                getMessage("LayoutMsg/ShopInfo_00", "0015", message);
            setWidgetString_0(mSubTextPart1->getLayout(), "T_Text_00", message);
        }

        if (mSubTextPart2)
            mSubTextPart2->setStateFrame2();
        break;

    case 2:
        if (mSubTextPart2)
            mSubTextPart2->setNumTextAndState(value, state);

        if (mSubTextPart1)
            mSubTextPart1->setStateFrame2();
        break;

    case 3:
        if (mSubTextPart1)
            mSubTextPart1->setStateFrame2();

        if (mSubTextPart2)
            mSubTextPart2->setStateFrame2();
        break;
    }
}

void ScreenShopInfo::setInfoTextMode(u32 mode, const sead::SafeString& name) {
    if (!mStateAnimator)
        return;

    mStateAnimator->Stop(static_cast<f32>(mode));

    switch (mode) {
    case 0:
        if (mCaptionControl) {
            eui::MessageString message;
            getItemDescriptionMessage(name, message);
            mCaptionControl->changeText(message, 0);
            mCaptionControl->start();
        }
        break;
    case 1:
        setRecipeMaterials(name, false, -1);
        break;
    }
}

// NON_MATCHING: codegen only. The instruction sequence is identical apart from which values are
// kept in registers and which are spilled (the original spills the icon index and keeps the count
// flag; this build does the opposite), and the loop bound comparison is emitted signed instead of
// unsigned. The same calls, arguments and control flow are generated.
void ScreenShopInfo::setRecipeMaterials(const sead::SafeString& name, bool count_equipped,
                                        s32 icon_index) {
    sead::SafeArray<ksys::act::InfoData::RecipeInfo::Item, 3> materials;
    loadRecipeMaterials(materials.getBufferPtr(), name);

    s32 num_materials = 0;
    for (s32 i = 0; i < 3; ++i) {
        if (materials[i].name.isEmpty())
            break;

        ++num_materials;
    }

    s32 armor_index = -1;
    if (icon_index >= 0 && PauseMenuDataMgr::instance()) {
        const s32 num_parts = mMaterialParts.size();
        for (s32 i = 0; i < num_parts; ++i) {
            if (isPouchItemArmor(PauseMenuDataMgr::getType(materials[i].name))) {
                armor_index = i;
                break;
            }
        }
    }

    eui::MessageString message;
    sead::FixedSafeString<128> icon_path;

    for (s32 i = 0; i < mMaterialParts.size(); ++i) {
        if (!mMaterialParts[i])
            continue;

        if (i >= num_materials) {
            mMaterialParts[i]->setStateAnimFrame(3);
            mIconTextureSlots.releaseSlot(mMaterialParts[i]->getIconSlot());
            continue;
        }

        const ksys::act::InfoData::RecipeInfo::Item& material = materials[i];
        const s32 owned = getPorchItemCountByName(material.name, count_equipped);
        if (owned < material.num)
            mMaterialParts[i]->setStateAnimFrame(1);
        else
            mMaterialParts[i]->setStateAnimFrame(0);
        getItemNameMessage(material.name, message);
        mMaterialParts[i]->setNameText(message);
        mMaterialParts[i]->setOwnedNumText(owned);
        mMaterialParts[i]->setRequiredNumText(material.num);
        makeItemIconPath(material.name, &icon_path, armor_index == i ? icon_index : -1);
        mIconTextureSlots.requestSlotLoad(icon_path, mMaterialParts[i]->getIconSlot());
    }
}

void ScreenShopInfo::hidePorchNum() {
    if (mPorchStateAnimator)
        mPorchStateAnimator->StopAtMax();
}

void ScreenShopInfo::setHaveNum(s32 num) {
    if (!mPaHaveNumLayout)
        return;

    if (mPaHaveNumLayout->mAnimState != 2)
        mPaHaveNumLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);

    sead::FixedSafeString<8> text;
    text.format("%d", num);
    setWidgetString(mPaHaveNumLayout, "T_Num_00", text);
}

// NON_MATCHING: codegen only. The compiler orders the arguments of initIconTextureSlotsMaybe
// differently; the same values are passed and every other call is identical.
void ScreenShopInfo::initializeImpl(sead::Heap* heap) {
    auto* tag_processor =
        nn::ui2d::DynamicCastMaybe<ksys::ui::TagProcessor*,
                                   nn::font::TagProcessorBase<unsigned short>>(mTagProcessor);
    tag_processor->setAppTagDelegate(&mCookEffectMessageCallback);

    mTypeAnimator = mLayout->createAnimatorAuto("Type", true);
    if (mTypeAnimator)
        mTypeAnimator->StopAtMin();

    mParamAnimator = mLayout->createAnimatorAuto("Param", true);
    if (mParamAnimator)
        mParamAnimator->StopAtMin();

    mStateAnimator = mLayout->createAnimatorAuto("State", true);
    if (mStateAnimator)
        mStateAnimator->StopAtMin();

    mAlphaAnimator = mLayout->createAnimatorAuto("Alpha", true);
    if (mAlphaAnimator)
        mAlphaAnimator->StopAtMin();

    auto* icon_layout = mLayout->findPartsLayout("Pa_ItemIcon_00");
    if (icon_layout) {
        mIconStateAnimator = icon_layout->createAnimatorAuto("State", true);
        if (mIconStateAnimator)
            mIconStateAnimator->StopAtMin();
    }

    auto* item_name_part = nn::ui2d::DynamicCastMaybe<PaShopItemNamePart*>(
        nn::ui2d::DynamicCastMaybe<PartBase*>(getControlByGroupIndex(0, 0)));
    mItemInfoPart = item_name_part;
    if (item_name_part) {
        auto* heart = findControlWithParentLayoutTyped<eui::TraceGaugeControl>(
            this, "Pa_ParamHeart_00", "Pa_ItemName_00");
        item_name_part->setParamHeartPart(heart);
    }

    mSubTextPart1 = getShopInfoSubTextPartByGroupIndex(this, 1, 0);
    mSubTextPart2 = getShopInfoSubTextPartByGroupIndex(this, 2, 0);
    mCaptionControl = findControlByNameTyped<eui::LetterAnimControl>(this, "T_Caption_00");

    const s32 num = getNumControlsInGroup(3);
    mMaterialParts.allocBuffer(num, heap, 8);
    for (s32 i = 0; i < num; ++i) {
        auto* part = nn::ui2d::DynamicCastMaybe<PaShopMaterialPart*>(
            nn::ui2d::DynamicCastMaybe<PartBase*>(getControlByGroupIndex(3, i)));
        mMaterialParts.insert(i, part);
    }

    mPaPorchLayout = mLayout->findPartsLayout("Pa_Porch_00");
    if (mPaPorchLayout)
        mPorchStateAnimator = mPaPorchLayout->createAnimatorAuto("State", true);

    mStarNumWidget.setup(mLayout->findPartsLayout("Pa_Star_00"));

    mPaHaveNumLayout = mLayout->findPartsLayout("Pa_HaveNum_00");
    if (mPaHaveNumLayout) {
        mPaHaveNumLayout->startAnimCloseImpl_(false, true);
        setButtonIconGlyphText(mPaHaveNumLayout, "T_Icon_01", 7);
    }

    initIconTextureSlotsMaybe(&mIconTextureSlots, heap, 0, num + 1, "ShopInfo_00Screen");

    if (icon_layout) {
        auto* pane = icon_layout->GetPane()->FindPaneByName("P_Icon_00", true);
        if (pane)
            mIconTextureSlots.setIconSlotMaterial(0, pane->GetMaterial(0), 1);
    }

    for (s32 i = 0; i < num; ++i) {
        if (!mMaterialParts[i])
            continue;

        mIconTextureSlots.setIconSlotMaterial(i + 1, mMaterialParts[i]->getIconPaneMaterial(), 0);
        mMaterialParts[i]->setIconSlot(i + 1);
    }
}

}  // namespace uking::ui
