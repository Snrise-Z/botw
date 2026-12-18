#include "Game/UI/uiScreenShopHorse.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Horse/HorseColorInfoMgr.h"
#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/UI/uiScreenShopBG.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/ControllerEnableRequester.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiPictureMaterial.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/System/UI/euiUIController.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("ShopHorse_00");
static const sead::SafeString sMessageSet("LayoutMsg/ShopHorse_00");
/// The horse temperaments, ordered from the slowest to the fastest.
static const sead::SafeString sGaitNames[5] = {
    "Slowest", "Slow", "Normal", "Fast", "Fastest",
};

/// The game-data keys of a horse the player owns.
static const sead::SafeString sHorseUserName("Horse_UserName");
static const sead::SafeString sHorseActorName("Horse_ActorName");
static const sead::SafeString sHorseManeName("Horse_ManeName");
static const sead::SafeString sHorseFamiliarity("Horse_Familiarity");
static const sead::SafeString sHorseCollarType("Horse_CollarType");
/// The game-data keys of a horse the player has lost.
static const sead::SafeString sDeadHorseUserName("DeadHorse_UserName");
static const sead::SafeString sDeadHorseActorName("DeadHorse_ActorName");
static const sead::SafeString sDeadHorseManeName("DeadHorse_ManeName");
static const sead::SafeString sDeadHorseFamiliarity("DeadHorse_Familiarity");
static const sead::SafeString sDeadHorseCollarType("DeadHorse_CollarType");

// NON_MATCHING: the fields are cleared in a different order and the default colors are
// materialised directly instead of being loaded from the constant pool; the values are
// identical.
ScreenShopHorse::ScreenShopHorse() {
    mStateAnimator = nullptr;
    mMode = Mode_None;
    mTimer = 0.0f;
    mSelectedHorseIndex = -1;
    mInfoLayout = nullptr;
    mCharacterAnimator = nullptr;
    for (s32 i = 0; i < NumParamGauges; ++i)
        mParamGauges[i] = nullptr;
    mHorseCaptureLayout = nullptr;
    mSpAnimator = nullptr;
    mBodyAnimator = nullptr;
    mHairAnimator = nullptr;
    mEyeAnimator = nullptr;
    mBodyMaterial = nullptr;
    mNoseMaterial = nullptr;
    mHairMaterial = nullptr;
    mConstColor1 = sead::Color4u8(0, 0, 0, 0xff);
    mConstColor0 = sead::Color4u8(0xff, 0xff, 0xff, 0xff);
    mConstColor2 = sead::Color4u8(0xff, 0xff, 0xff, 0xff);
    mManeColor = sead::Color4u8(0xff, 0xff, 0xff, 0xff);
    mPlayCloseSound = false;
    for (s32 i = 0; i < NumShopEntries; ++i) {
        mShopBtnLayouts[i] = nullptr;
        mShopButtons[i] = nullptr;
        mShopHorseStateAnimators[i] = nullptr;
        mShopStateAnimators[i] = nullptr;
    }
}

ScreenShopHorse::~ScreenShopHorse() = default;

// NON_MATCHING: the static string object is addressed with a pre-indexed load instead of a base
// plus offset; the returned string is identical.
const char* ScreenShopHorse::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenShopHorse::initializeImpl(sead::Heap* heap) {
    mStateAnimator = mLayout->createAnimatorAuto("State", false);

    mShopBtnLayouts[0] = findPartsLayout_("Pa_ShopBtn_00");
    mShopBtnLayouts[1] = findPartsLayout_("Pa_ShopBtn_01");
    mShopBtnLayouts[2] = findPartsLayout_("Pa_ShopBtn_02");
    mShopBtnLayouts[3] = findPartsLayout_("Pa_ShopBtn_03");
    mShopBtnLayouts[4] = findPartsLayout_("Pa_ShopBtn_04");

    mShopButtons[0] = mButtonGroup->FindButtonByTag(0x53);
    mShopHorseStateAnimators[0] =
        mShopButtons[0]->getLayout()->createAnimatorAuto("HorseState", false);
    mShopStateAnimators[0] = mShopButtons[0]->getLayout()->createAnimatorAuto("State", false);

    mShopButtons[1] = mButtonGroup->FindButtonByTag(0x54);
    mShopHorseStateAnimators[1] =
        mShopButtons[1]->getLayout()->createAnimatorAuto("HorseState", false);
    mShopStateAnimators[1] = mShopButtons[1]->getLayout()->createAnimatorAuto("State", false);

    mShopButtons[2] = mButtonGroup->FindButtonByTag(0x55);
    mShopHorseStateAnimators[2] =
        mShopButtons[2]->getLayout()->createAnimatorAuto("HorseState", false);
    mShopStateAnimators[2] = mShopButtons[2]->getLayout()->createAnimatorAuto("State", false);

    mShopButtons[3] = mButtonGroup->FindButtonByTag(0x56);
    mShopHorseStateAnimators[3] =
        mShopButtons[3]->getLayout()->createAnimatorAuto("HorseState", false);
    mShopStateAnimators[3] = mShopButtons[3]->getLayout()->createAnimatorAuto("State", false);

    mShopButtons[4] = mButtonGroup->FindButtonByTag(0x57);
    mShopHorseStateAnimators[4] =
        mShopButtons[4]->getLayout()->createAnimatorAuto("HorseState", false);
    mShopStateAnimators[4] = mShopButtons[4]->getLayout()->createAnimatorAuto("State", false);

    setPrimaryBoxCursorNodeByTag_(0x53);

    mInfoLayout = findPartsLayout_("Pa_Info_00");
    if (mInfoLayout) {
        mParamGauges[0] = findControlByNameTyped<eui::TraceGaugeControl>(this, "Pa_Param_00");
        mParamGauges[1] = findControlByNameTyped<eui::TraceGaugeControl>(this, "Pa_Param_01");
        mParamGauges[2] = findControlByNameTyped<eui::TraceGaugeControl>(this, "Pa_Param_02");
        mParamGauges[3] = findControlByNameTyped<eui::TraceGaugeControl>(this, "Pa_Param_03");
        mCharacterAnimator = mInfoLayout->createAnimatorAuto("Character", false);
    }

    mHorseCaptureLayout = findPartsLayout_("Pa_HorseCapture_00");
    if (mHorseCaptureLayout) {
        mSpAnimator = mHorseCaptureLayout->createAnimatorAuto("Sp", true);
        if (mSpAnimator)
            mSpAnimator->StopAtMin();

        mBodyAnimator = mHorseCaptureLayout->createAnimatorAuto("Body", true);
        if (mBodyAnimator)
            mBodyAnimator->StopAtMin();

        mHairAnimator = mHorseCaptureLayout->createAnimatorAuto("Hair", true);
        if (mHairAnimator)
            mHairAnimator->StopAtMin();

        mEyeAnimator = mHorseCaptureLayout->createAnimatorAuto("Eye", false);
        if (mEyeAnimator)
            mEyeAnimator->StopAtMin();

        if (auto* picture =
                castToPictureEx(mHorseCaptureLayout->GetPane()->FindPaneByName("P_Body_00", true)))
            mBodyMaterial = picture->GetMaterial();
        if (auto* picture =
                castToPictureEx(mHorseCaptureLayout->GetPane()->FindPaneByName("P_Nose_00", true)))
            mNoseMaterial = picture->GetMaterial();
        if (auto* picture =
                castToPictureEx(mHorseCaptureLayout->GetPane()->FindPaneByName("P_Hair_00", true)))
            mHairMaterial = picture->GetMaterial();
    }
}

// NON_MATCHING: the mode switch is lowered to range comparisons instead of the target's jump
// table, and the stack slots differ; the calls and values are identical.
void ScreenShopHorse::setMode(s32 mode) {
    mMode = mode;

    if (static_cast<u32>(mode) > Mode_ReceptionResurrect)
        return;

    switch (mode) {
    case Mode_Reception:
    case Mode_ReceptionRelease:
        ksys::gdt::setFlag_Horse_SelectedIndex(-1, false);
        ksys::gdt::setFlag_Horse_IsSelected(false, false);
        mStateAnimator->Stop(0.0f);
        mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
        updateOwnedHorseNameButtons();
        if (const s32 index = ksys::gdt::getFlag_Horse_ActiveIndex(false);
            static_cast<u32>(index) <= 4) {
            if (auto* animator = mShopHorseStateAnimators[index])
                animator->Stop(1.0f);
        }
        open(static_cast<eui::Screen::OpenOption>(1));
        break;

    case Mode_InfoOnHorse:
    case Mode_InfoOnNamedHorse:
        mStateAnimator->Stop(1.0f);
        if (mode == Mode_InfoOnNamedHorse) {
            const char* new_name = nullptr;
            ksys::gdt::getFlag_Horse_NewName(&new_name, false);
            if (new_name)
                setLayoutPaneTextFromUtf8(mInfoLayout, "T_Name_00", new_name);
        } else {
            eui::MessageString message;
            getMessage(sMessageSet, "0000", message);
            setWidgetString_0(mInfoLayout, "T_Name_00", message);
        }

        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;

        {
            auto& link = uking::act::HorseMgr::instance()->getRiddenHorseLink();
            if (link.hasProc() && !uking::act::HorseMgr::instance()->isActiveHorseLink(link)) {
                ksys::act::ActorLinkConstDataAccess access;
                if (link.hasProc() && ksys::act::acquireActor(&link, &access)) {
                    setHorseParamGauges(access.getName(),
                                        uking::act::HorseBase::getFamiliarityMaybe(access));

                    s32 animal_type = uking::act::HorseBase::getRiddenAnimalType(access);
                    s32 nature = uking::act::HorseBase::getNature(access);
                    const s32 collar_type = uking::act::HorseBase::getCollarTypeMaybe(access);
                    updateShopHorseAppearancePanes(&animal_type, &nature, collar_type);

                    const sead::SafeString& mane_name = uking::act::HorseBase::getManeName(access);
                    setAnimFrameFromNameSuffixNumber(mane_name, mHairAnimator, mane_name);
                }
            }
        }
        open(static_cast<eui::Screen::OpenOption>(1));
        break;

    case Mode_ReceptionResurrect:
        ksys::gdt::setFlag_Horse_SelectedIndex(-1, false);
        ksys::gdt::setFlag_Horse_IsSelected(false, false);
        mStateAnimator->Stop(2.0f);
        mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
        updateDeadHorseNameButtons();
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
}

// NON_MATCHING: only the register allocation and the order in which the large-horse name
// comparison is set up differ; the calls and values are identical.
void ScreenShopHorse::setHorseParamGauges(const sead::SafeString& name, f32 familiarity) {
    if (name.isEmpty())
        return;

    auto* info_data = ksys::act::InfoData::instance();

    const s32 life = ksys::act::getGeneralLife(info_data, name.cstr());
    s32 life_rank;
    if (life < 101)
        life_rank = 1;
    else if (life < 151)
        life_rank = 2;
    else if (life < 201)
        life_rank = 3;
    else if (life < 251)
        life_rank = 4;
    else
        life_rank = 5;

    {
        sead::FormatFixedSafeString<5> text("%d", life_rank);
        setWidgetString(mParamGauges[0]->getLayout(), "T_ParamNum_00", text);
    }
    const f32 life_gauge = static_cast<f32>(life_rank) * 20.0f;
    mParamGauges[0]->setGaugeValue(life_gauge);
    mParamGauges[0]->setTracingValue(life_gauge);

    sead::FixedSafeString<16> variation;
    variation.copy(ksys::act::getHorseASVariation(info_data, name.cstr()));
    s32 gait_rank = 0;
    for (s32 i = 0; i < 5; ++i) {
        if (variation == sGaitNames[i]) {
            gait_rank = i + 1;
            break;
        }
    }
    {
        sead::FormatFixedSafeString<5> text("%d", gait_rank);
        setWidgetString(mParamGauges[1]->getLayout(), "T_ParamNum_00", text);
    }
    const f32 gait_gauge = static_cast<f32>(gait_rank) * 20.0f;
    mParamGauges[1]->setGaugeValue(gait_gauge);
    mParamGauges[1]->setTracingValue(gait_gauge);

    s32 gear_charge;
    static const sead::SafeString sLargeHorseName("GameRomHorse00L");
    if (name == sLargeHorseName) {
        gear_charge = 0;
    } else {
        gear_charge =
            sead::Mathi::clamp(ksys::act::getHorseGearTopChargeNum(info_data, name.cstr()), 0, 5);
    }
    {
        sead::FormatFixedSafeString<5> text("%d", gear_charge);
        setWidgetString(mParamGauges[2]->getLayout(), "T_ParamNum_00", text);
    }
    const f32 gear_gauge = static_cast<f32>(gear_charge) * 20.0f;
    mParamGauges[2]->setGaugeValue(gear_gauge);
    mParamGauges[2]->setTracingValue(gear_gauge);

    const s32 familiarity_value = sead::Mathf::floor(familiarity * 100.0f);
    {
        sead::FormatFixedSafeString<5> text("%d", familiarity_value);
        setWidgetString(mParamGauges[3]->getLayout(), "T_ParamNum_00", text);
    }
    mParamGauges[3]->setGaugeValue(static_cast<f32>(familiarity_value));
    mParamGauges[3]->setTracingValue(static_cast<f32>(familiarity_value));

    mCharacterAnimator->Stop(static_cast<f32>(ksys::act::getHorseNature(info_data, name.cstr())));
}

// NON_MATCHING: only the register allocation and the temporary string used by the name lookup
// differ; the calls and values are identical.
void ScreenShopHorse::updateOwnedHorseNameButtons() {
    for (s32 i = 0; i < NumShopEntries; ++i) {
        const char* raw_name;
        ksys::gdt::getFlag_Horse_UserName(&raw_name, i, false);
        sead::FixedSafeString<64> user_name;
        user_name.copy(raw_name);

        if (user_name.isEmpty()) {
            if (auto* button = mShopButtons[i]) {
                button->PlayDisableAnim(true);
                button->SetActive(false);
            }
            continue;
        }

        if (auto* layout = mShopBtnLayouts[i])
            setLayoutPaneTextFromUtf8(layout, "T_Btn_00", user_name.cstr());

        if (auto* button = mShopButtons[i]) {
            button->PlayDisableAnim(false);
            button->SetActive(true);
            if (auto* pane = button->getLayout()->GetPane()->FindPaneByName("N_State_00", true))
                pane->Show();
        }

        if (auto* animator = mShopHorseStateAnimators[i])
            animator->Stop(0.0f);
        if (auto* animator = mShopStateAnimators[i])
            animator->Stop(0.0f);
    }
}

// NON_MATCHING: only the register allocation and the temporary string used by the name lookup
// differ; the calls and values are identical.
void ScreenShopHorse::updateDeadHorseNameButtons() {
    for (s32 i = 0; i < NumShopEntries; ++i) {
        const char* raw_name;
        ksys::gdt::getFlag_DeadHorse_UserName(&raw_name, i, false);
        sead::FixedSafeString<64> user_name;
        user_name.copy(raw_name);

        if (user_name.isEmpty()) {
            if (auto* button = mShopButtons[i]) {
                button->PlayDisableAnim(true);
                button->SetActive(false);
            }
            continue;
        }

        if (auto* layout = mShopBtnLayouts[i])
            setLayoutPaneTextFromUtf8(layout, "T_Btn_00", user_name.cstr());

        if (auto* button = mShopButtons[i]) {
            button->PlayDisableAnim(false);
            button->SetActive(true);
            if (auto* pane = button->getLayout()->GetPane()->FindPaneByName("N_State_00", true))
                pane->Hide();
        }

        if (auto* animator = mShopHorseStateAnimators[i])
            animator->Stop(0.0f);
        if (auto* animator = mShopStateAnimators[i])
            animator->Stop(0.0f);
    }
}

// NON_MATCHING: register allocation and instruction ordering differ; identical logic.
void ScreenShopHorse::onUpdate() {
    const s32 mode = mMode;
    if (mode >= Mode_Reception) {
        mButtonGroup->mFlags = ksys::gdt::getFlag_Horse_IsSelected(false) ?
                                   (mButtonGroup->mFlags & ~eui::ButtonGroup::Flag_InputEnabled) :
                                   (mButtonGroup->mFlags | eui::ButtonGroup::Flag_InputEnabled);
    }

    if (isOpened() && (mButtonGroup->mFlags & eui::ButtonGroup::Flag_InputEnabled)) {
        if (mTimer < ksys::ui::UI::instance()->getScreenShopCloseTime()) {
            mTimer += getAnimationStep_();
        } else if ((mFlags & ksys::ui::ScreenBaseEx::Flag_CanCloseByBoxCursor) &&
                   getBoxCursorNode_() && mUIController && mUIController->isBoxCursorActive_()) {
            mPlayCloseSound = true;
            inactivateBoxCursor_();
            close(static_cast<eui::Screen::CloseOption>(-1));
        }
    }

    if (mSelectedHorseIndex < 0)
        return;
    if (mHorseCaptureLayout->mAnimState != 0)
        return;

    if (mode >= Mode_Reception) {
        const bool resurrect = mode == Mode_ReceptionResurrect;

        const char* actor_name;
        ksys::gdt::getStr64ByKey(&actor_name, resurrect ? sDeadHorseActorName : sHorseActorName,
                                 mSelectedHorseIndex, false);
        s32 animal_type =
            ksys::act::getHorseUnitRiddenAnimalType(ksys::act::InfoData::instance(), actor_name);
        s32 nature = ksys::act::getHorseNature(ksys::act::InfoData::instance(), actor_name);
        const s32 collar_type = ksys::gdt::getS32ByKey(
            resurrect ? sDeadHorseCollarType : sHorseCollarType, mSelectedHorseIndex, false);
        updateShopHorseAppearancePanes(&animal_type, &nature, collar_type);

        const char* mane_name;
        ksys::gdt::getStr64ByKey(&mane_name, resurrect ? sDeadHorseManeName : sHorseManeName,
                                 mSelectedHorseIndex, false);
        setAnimFrameFromNameSuffixNumber(mane_name, mHairAnimator, mane_name);
    }

    mHorseCaptureLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
}

// NON_MATCHING: register allocation and instruction scheduling differ; identical logic.
void ScreenShopHorse::onOpenStart() {
    mHorseCaptureLayout->startAnimCloseImpl_(false, true);
    mSelectedHorseIndex = 0;
    createAndLoadScreenIfNeededImpl(0x12, nullptr);

    if (auto* bg = sead::DynamicCast<ScreenShopBG>(eui::ScreenMgr::instance()->getScreen(0x12)))
        bg->open(static_cast<eui::Screen::OpenOption>(1));

    if (mMode >= Mode_Reception) {
        const bool resurrect = mMode == Mode_ReceptionResurrect;

        const char* raw_name;
        ksys::gdt::getStr64ByKey(&raw_name, resurrect ? sDeadHorseUserName : sHorseUserName,
                                 mSelectedHorseIndex, false);
        sead::FixedSafeString<64> user_name;
        user_name.copy(raw_name);
        if (!user_name.isEmpty()) {
            setLayoutPaneTextFromUtf8(mInfoLayout, "T_Name_00", user_name.cstr());

            const char* actor_name;
            ksys::gdt::getStr64ByKey(&actor_name, resurrect ? sDeadHorseActorName : sHorseActorName,
                                     mSelectedHorseIndex, false);
            const f32 familiarity = ksys::gdt::getF32ByKey(
                resurrect ? sDeadHorseFamiliarity : sHorseFamiliarity, mSelectedHorseIndex, false);
            setHorseParamGauges(actor_name, familiarity);

            s32 animal_type = ksys::act::getHorseUnitRiddenAnimalType(
                ksys::act::InfoData::instance(), actor_name);
            s32 nature = ksys::act::getHorseNature(ksys::act::InfoData::instance(), actor_name);
            const s32 collar_type = ksys::gdt::getS32ByKey(
                resurrect ? sDeadHorseCollarType : sHorseCollarType, mSelectedHorseIndex, false);
            updateShopHorseAppearancePanes(&animal_type, &nature, collar_type);

            const char* mane_name;
            ksys::gdt::getStr64ByKey(&mane_name, resurrect ? sDeadHorseManeName : sHorseManeName,
                                     mSelectedHorseIndex, false);
            setAnimFrameFromNameSuffixNumber(mane_name, mHairAnimator, mane_name);
        }
    }

    if (auto* requester = uking::ControllerEnableRequester::instance())
        requester->setRequestState(0, 1);

    if (auto* layout = findPartsLayout_("Pa_GuideA_00"))
        layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
    if (auto* layout = findPartsLayout_("Pa_GuideB_00"))
        layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);

    mPlayCloseSound = false;
}

void ScreenShopHorse::onOpenEnd() {
    mTimer = 0.0f;
}

void ScreenShopHorse::onCloseStart() {
    mMode = Mode_None;
    mBoxCursorNode = nullptr;

    if (auto* bg = sead::DynamicCast<ScreenShopBG>(eui::ScreenMgr::instance()->getScreen(0x12)))
        bg->close(static_cast<eui::Screen::CloseOption>(-1));

    if (mPlayCloseSound)
        invokeSoundLink2Event_("mc_Close");
}

// NON_MATCHING: the request state is materialized as a 64-bit value rather than 32-bit (same
// value).
void ScreenShopHorse::onCloseEnd() {
    if (auto* requester = uking::ControllerEnableRequester::instance())
        requester->setRequestState(0, 2);
}

// NON_MATCHING: prologue stack usage and register allocation differ; equivalent comparison forms.
void ScreenShopHorse::onButtonOnStart(eui::AnimButton* button) {
    const s32 index = button->mTag - 0x53;
    if (index < 0)
        return;
    if (mSelectedHorseIndex == index)
        return;

    const bool resurrect = mMode == Mode_ReceptionResurrect;

    const char* raw_name;
    ksys::gdt::getStr64ByKey(&raw_name, resurrect ? sDeadHorseUserName : sHorseUserName, index,
                             false);
    sead::FixedSafeString<64> user_name;
    user_name.copy(raw_name);
    if (user_name.isEmpty())
        return;

    setLayoutPaneTextFromUtf8(mInfoLayout, "T_Name_00", user_name.cstr());

    const char* actor_name;
    ksys::gdt::getStr64ByKey(&actor_name, resurrect ? sDeadHorseActorName : sHorseActorName, index,
                             false);
    const f32 familiarity =
        ksys::gdt::getF32ByKey(resurrect ? sDeadHorseFamiliarity : sHorseFamiliarity, index, false);
    setHorseParamGauges(actor_name, familiarity);

    if (mHorseCaptureLayout->mAnimState == 1 || mHorseCaptureLayout->mAnimState == 2)
        mHorseCaptureLayout->startAnimCloseImpl_(false, false);
    mSelectedHorseIndex = index;
}

void ScreenShopHorse::onButtonDownStart(eui::AnimButton* button) {
    ksys::gdt::setFlag_Horse_SelectedIndex(button->mTag - 0x53, false);
    ksys::gdt::setFlag_Horse_IsSelected(true, false);
}

// NON_MATCHING: setAnimFrameFromNameSuffixNumber() is still undecompiled in this build, so the
// compiler cannot drop its unused first argument and sets it up on every call; logic is otherwise
// identical.
void ScreenShopHorse::updateShopHorseAppearancePanes(s32* animal_type, s32* nature,
                                                     s32 collar_type) {
    if (mSpAnimator) {
        if (*animal_type == 6) {
            mSpAnimator->Stop(1.0f);
            return;
        }
        mSpAnimator->Stop(0.0f);
    }

    auto* mgr = uking::HorseColorInfoMgr::instance();
    if (!mgr)
        return;

    mgr->applyColorMaterialAnim(*animal_type, *nature, collar_type);

    // initHorseColorInfoDefaults() fills in every field below, so the original does not
    // default-construct `info`; sead's Color4f/FixedSafeString constructors would otherwise emit
    // stores that the original does not have.
    alignas(HorseColorInfo) u8 info_buffer[sizeof(HorseColorInfo)];
    HorseColorInfo& info = *reinterpret_cast<HorseColorInfo*>(info_buffer);
    initHorseColorInfoDefaults(&info);
    mgr->getHorseColorInfo(&info);

    setBodyConstColor1(info.mConstColor1);
    setBodyConstColor0(info.mConstColor0);
    setBodyConstColor2(info.mConstColor2);
    setShopHorseManeColorMaybe(this, info.mManeColor.r, info.mManeColor.g, info.mManeColor.b,
                               info.mManeColor.a);
    setAnimFrameFromNameSuffixNumber(info.mManeTextureName, mEyeAnimator, info.mManeTextureName);
    setAnimFrameFromNameSuffixNumber(info.mBodyTextureName, mBodyAnimator, info.mBodyTextureName);
}

// NON_MATCHING: the color is packed into the material word byte-by-byte instead of copied whole,
// and a few instructions are reordered.
void ScreenShopHorse::setBodyConstColor1(const sead::Color4f& color) {
    const f32 gray = color.r * 0.298912f + color.g * 0.586611f + color.b * 0.114478f;
    f32 r = sead::Mathf::clamp(gray + (color.r - gray), 0.0f, 1.0f);
    f32 g = sead::Mathf::clamp(gray + (color.g - gray), 0.0f, 1.0f);
    f32 b = sead::Mathf::clamp(gray + (color.b - gray), 0.0f, 1.0f);
    r = sead::Mathf::clamp(r * 5.0f, 0.0f, 1.0f);
    g = sead::Mathf::clamp(g * 5.0f, 0.0f, 1.0f);
    b = sead::Mathf::clamp(b * 5.0f, 0.0f, 1.0f);

    sead::Color4u8 color_u8(0, 0, 0, 0xff);
    color_u8.setf(r, g, b, 0.0f);
    mConstColor1.setGammaCollection(color_u8, 1.0f);

    if (auto* material = reinterpret_cast<eui::PictureMaterial*>(mBodyMaterial))
        material->mColor1 = mConstColor1;
}

// NON_MATCHING: the color is packed into the material word byte-by-byte instead of copied whole,
// and a few instructions are reordered.
void ScreenShopHorse::setBodyConstColor0(const sead::Color4f& color) {
    const f32 gray = color.r * 0.298912f + color.g * 0.586611f + color.b * 0.114478f;
    f32 r = sead::Mathf::clamp(gray + (color.r - gray), 0.0f, 1.0f);
    f32 g = sead::Mathf::clamp(gray + (color.g - gray), 0.0f, 1.0f);
    f32 b = sead::Mathf::clamp(gray + (color.b - gray), 0.0f, 1.0f);
    r = sead::Mathf::clamp(r * 5.0f, 0.0f, 1.0f);
    g = sead::Mathf::clamp(g * 5.0f, 0.0f, 1.0f);
    b = sead::Mathf::clamp(b * 5.0f, 0.0f, 1.0f);

    sead::Color4u8 color_u8(0, 0, 0, 0xff);
    color_u8.setf(r, g, b, 0.0f);
    mConstColor0.setGammaCollection(color_u8, 1.0f);

    if (auto* material = reinterpret_cast<eui::PictureMaterial*>(mBodyMaterial))
        material->mColor2 = mConstColor0;
}

// NON_MATCHING: the color is packed into the material word byte-by-byte instead of copied whole,
// and a few instructions are reordered.
void ScreenShopHorse::setBodyConstColor2(const sead::Color4f& color) {
    const f32 gray = color.r * 0.298912f + color.g * 0.586611f + color.b * 0.114478f;
    f32 r = sead::Mathf::clamp(gray + (color.r - gray), 0.0f, 1.0f);
    f32 g = sead::Mathf::clamp(gray + (color.g - gray), 0.0f, 1.0f);
    f32 b = sead::Mathf::clamp(gray + (color.b - gray), 0.0f, 1.0f);
    r = sead::Mathf::clamp(r * 5.0f, 0.0f, 1.0f);
    g = sead::Mathf::clamp(g * 5.0f, 0.0f, 1.0f);
    b = sead::Mathf::clamp(b * 5.0f, 0.0f, 1.0f);

    sead::Color4u8 color_u8(0, 0, 0, 0xff);
    color_u8.setf(r, g, b, 0.0f);
    mConstColor2.setGammaCollection(color_u8, 1.0f);

    if (auto* material = reinterpret_cast<eui::PictureMaterial*>(mNoseMaterial))
        material->mColor2 = mConstColor2;
}

bool ScreenShopHorse::isEnableControl() const {
    return true;
}

void ScreenShopHorse::requestOpen() {}

}  // namespace uking::ui