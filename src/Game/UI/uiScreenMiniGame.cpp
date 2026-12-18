#include "Game/UI/uiScreenMiniGame.h"

#include <math/seadMathCalcCommon.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/ui2dPaneView.h"

namespace uking::ui {

/// @return whether the part layout is being opened or is already open, i.e. whether the part is
/// visible. mAnimState is 1 while the open animation runs and 2 once it has finished.
static bool isOpenedOrOpening(const eui::LayoutEx* layout) {
    return layout->mAnimState == 1 || layout->mAnimState == 2;
}

static const sead::SafeString sLayoutName("MiniGame_00");
static const sead::FixedSafeString<256> sMessageSet("LayoutMsg/MiniGame_00");
/// The widget that shows the timer text.
static const sead::SafeString sNumWidgetName("T_Num_00");
/// The message ids of the "good" and "failed" texts of the race result part.
static const sead::SafeString sGoodResultMessageId("0000");
static const sead::SafeString sFailedResultMessageId("0001");

/// The layout names of the parts, in ScreenMiniGame::PartId order.
static const sead::SafeString sPartNames[] = {
    "Pa_Timer_00",      "Pa_Golf_00",   "Pa_Mato_00",      "Pa_Distance_00",
    "Pa_CheckPoint_00", "Pa_Finish_00", "Pa_NewRecord_00",
};
static const sead::Buffer<const sead::SafeString> sPartNamesTable(sPartNames);

/// The "State" animation of the timer part.
static const sead::SafeString sTimerStateAnimNames[] = {"State"};
static const sead::Buffer<const sead::SafeString> sTimerStateAnimNamesTable(sTimerStateAnimNames);

/// The animations of the target count part: the count-up and the mode animations.
static const sead::SafeString sTargetAnimNames[] = {"CountUp", "Mode"};
static const sead::Buffer<const sead::SafeString> sTargetAnimNamesTable(sTargetAnimNames);

/// The counter parts, which cannot be shown while another counter screen is open.
static const s32 sCounterPartIds[] = {ScreenMiniGame::Part_CheckPoint, ScreenMiniGame::Part_Target,
                                      ScreenMiniGame::Part_Golf};
static const sead::Buffer<const s32> sCounterParts(sCounterPartIds);

// NON_MATCHING: the compiler schedules the vtable and member-initialisation stores in a
// different order; the same initial values are stored.
ScreenMiniGame::ScreenMiniGame() {
    for (s32 i = 0; i < NumParts; ++i)
        mPartLayouts[i] = nullptr;
    mTimerMoveAnim = nullptr;
    mOpenPartMask = 0;
    mTimerStateAnim = nullptr;
    mTimerMs = 0;
    mPlayTimerStateAnim = false;
    mGolfCountPrev = 0;
    mNumTargetsCountUpAnim = nullptr;
    mNumTargetsModeAnim = nullptr;
    mNumTargetsPrev = 0;
    mFlyDistance = 0.0f;
    mCheckPointPrev = 0;
    mCheckPointCountUpAnim = nullptr;
    mCheckPointTypeAnim = nullptr;
    mNewRecordTypeAnim = nullptr;
}

// The SafeString destructor is an empty defaulted function in this tree, so the implicit member
// destruction is folded away and the compiler then also drops the vtable-pointer resets that the
// original destructor performs. Destroying one key member explicitly keeps the generated code
// identical to the original; it has no effect at run time.
ScreenMiniGame::~ScreenMiniGame() {
    mGolfCountKey.~SafeStringBase();
}

// NON_MATCHING: the address of the static layout name is materialised differently (the original
// reaches it through a larger static block); the same string is returned.
const char* ScreenMiniGame::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: the compiler re-checks mPartLayouts[Part_Target] before each of the two animator
// lookups and schedules the virtual string calls differently; the same animators are created.
void ScreenMiniGame::initializeImpl(sead::Heap* heap) {
    for (s32 i = 0; i < NumParts; ++i)
        mPartLayouts[i] = findPartsLayout_(sPartNamesTable[i].cstr());

    mTimerMoveAnim = mLayout->createAnimatorAuto("TimerMove", true);

    if (mPartLayouts[Part_Timer]) {
        mTimerStateAnim = mPartLayouts[Part_Timer]->createAnimatorAuto(
            sTimerStateAnimNamesTable[0].cstr(), false);
    }

    if (mPartLayouts[Part_Target]) {
        mNumTargetsCountUpAnim =
            mPartLayouts[Part_Target]->createAnimatorAuto(sTargetAnimNamesTable[0].cstr(), false);
        mNumTargetsModeAnim =
            mPartLayouts[Part_Target]->createAnimatorAuto(sTargetAnimNamesTable[1].cstr(), false);
    }

    if (mPartLayouts[Part_CheckPoint]) {
        mCheckPointCountUpAnim =
            mPartLayouts[Part_CheckPoint]->createAnimatorAuto("CountUp", false);
        mCheckPointTypeAnim = mPartLayouts[Part_CheckPoint]->createAnimatorAuto("Type", false);
    }

    setupResultTextWidgets();
}

// NON_MATCHING: register allocation and the reloading of the result part layout pointer differ;
// the same animator and widget texts are set up.
void ScreenMiniGame::setupResultTextWidgets() {
    if (!mPartLayouts[Part_NewRecord])
        return;

    eui::LayoutEx* layout = mPartLayouts[Part_NewRecord];
    mNewRecordTypeAnim = layout->createAnimatorAuto("Type", false);

    eui::MessageString message;
    getMessage(sMessageSet, sGoodResultMessageId, message);
    setWidgetString_0(layout, "T_Good_00", message);
    getMessage(sMessageSet, sFailedResultMessageId, message);
    setWidgetString_0(layout, "T_Failed_00", message);
}

// NON_MATCHING: instruction scheduling and branch layout differ; the same updates are performed.
void ScreenMiniGame::onUpdate() {
    for (s32 i = 0; i < sCounterParts.size(); ++i) {
        const s32 part = sCounterParts[i];
        if (!(mOpenPartMask & (1 << part)))
            continue;

        if (isOtherCounterScreenOpenMaybe(-1)) {
            if (static_cast<u32>(part) > Part_NewRecord)
                continue;
            eui::LayoutEx* layout = mPartLayouts[part];
            if (!layout)
                continue;
            if (layout->mAnimState == 2)
                layout->startAnimCloseImpl_(false, false);
        } else {
            if (static_cast<u32>(part) > Part_NewRecord)
                continue;
            eui::LayoutEx* layout = mPartLayouts[part];
            if (!layout)
                continue;
            if (layout->mAnimState != 0)
                continue;

            openPart(part, false);

            if (part == Part_Golf) {
                const s32 count = ksys::gdt::getS32ByKey(mGolfCountKey.getStringTop(), false);
                sead::FormatFixedSafeString<32> text("%d", count);
                setWidgetString(mPartLayouts[Part_Golf], "T_Num_00", text);
                mGolfCountPrev = count;
            } else if (part == Part_Target) {
                const s32 count = ksys::gdt::getS32ByKey(mNumTargetsKey.getStringTop(), false);
                sead::FormatFixedSafeString<32> text("%d", count);
                setWidgetString(mPartLayouts[Part_Target], "T_Num_00", text);
                mNumTargetsPrev = count;
            } else if (part == Part_CheckPoint) {
                const s32 count = ksys::gdt::getS32ByKey(mCheckPointKey.getStringTop(), false);
                sead::FormatFixedSafeString<32> text("%d", count);
                setWidgetString(mPartLayouts[Part_CheckPoint], "T_Num_00", text);
                mCheckPointPrev = count;
            }
        }
    }

    updateTimerDisplay();
    updateNumTargetsCounter();

    if (eui::LayoutEx* layout = mPartLayouts[Part_Distance]) {
        if (isOpenedOrOpening(layout)) {
            if (getF32FlagIfCopied(&mFlyDistance, mFlyDistanceKey)) {
                const s32 meters = static_cast<s32>(mFlyDistance);
                const s32 fraction =
                    static_cast<s32>((mFlyDistance - static_cast<f32>(meters)) * 10.0f);
                sead::FormatFixedSafeString<32> text("%d%s%1d", meters, getDecimalSeparator(0),
                                                     fraction);
                setWidgetString(mPartLayouts[Part_Distance], "T_Num_00", text);
            }
        }
    }

    updateCheckPointCounter();

    if (eui::LayoutEx* layout = mPartLayouts[Part_Finish]) {
        if (layout->mAnimState == 2)
            layout->startAnimCloseImpl_(false, true);
    }
}

// NON_MATCHING: register allocation and instruction scheduling differ; the same timer text and
// animation state changes are produced.
void ScreenMiniGame::updateTimerDisplay() {
    eui::LayoutEx* layout = mPartLayouts[Part_Timer];
    if (!layout)
        return;
    if (!isOpenedOrOpening(layout))
        return;

    const u64 timer = mTimerMs;
    const s32 hundredths = static_cast<s32>(timer / 10 % 100);

    if (mPlayTimerStateAnim) {
        const s32 seconds = static_cast<s32>(timer / 1000 % 60);
        const s32 minutes = static_cast<s32>(timer / 60000 % 60);
        if (minutes == 0 && seconds <= 9) {
            if (mTimerStateAnim->mFrame == 0.0f)
                mTimerStateAnim->PlayAuto(1.0f);
        } else if (mTimerStateAnim->mFrame == static_cast<f32>(mTimerStateAnim->GetFrameSize())) {
            mTimerStateAnim->PlayAuto(-1.0f);
        }
    }

    setWidgetNumberOrTimeString(layout, sNumWidgetName, 1, static_cast<s32>(timer / 1000),
                                hundredths);
}

// NON_MATCHING: the compiler reuses one stack slot for the temporary flag key and the formatted
// text and picks different registers; the same counter text is shown.
void ScreenMiniGame::updateNumTargetsCounter() {
    eui::LayoutEx* layout = mPartLayouts[Part_Target];
    if (!layout)
        return;
    if (!isOpenedOrOpening(layout))
        return;
    if (!ksys::gdt::Manager::instance()->getParam().get().getBuffer()->hasCopiedS32Flags())
        return;

    const s32 prev = mNumTargetsPrev;
    const s32 count = ksys::gdt::getS32ByKey(mNumTargetsKey.getStringTop(), false);
    sead::FormatFixedSafeString<32> text("%d", count);
    setWidgetString(layout, "T_Num_00", text);
    mNumTargetsPrev = count;

    if (count > prev)
        mNumTargetsCountUpAnim->PlayAuto(1.0f);
}

// NON_MATCHING: the compiler reuses one stack slot for the temporary flag key and the formatted
// text and picks different registers; the same counter text is shown.
void ScreenMiniGame::updateCheckPointCounter() {
    eui::LayoutEx* layout = mPartLayouts[Part_CheckPoint];
    if (!layout)
        return;
    if (!isOpenedOrOpening(layout))
        return;
    if (!ksys::gdt::Manager::instance()->getParam().get().getBuffer()->hasCopiedS32Flags())
        return;

    const s32 prev = mCheckPointPrev;
    const s32 count = ksys::gdt::getS32ByKey(mCheckPointKey.getStringTop(), false);
    sead::FormatFixedSafeString<32> text("%d", count);
    setWidgetString(layout, "T_Num_00", text);
    mCheckPointPrev = count;

    if (count > prev && mCheckPointCountUpAnim)
        mCheckPointCountUpAnim->PlayAuto(1.0f);
}

void ScreenMiniGame::onCloseStart() {
    mOpenPartMask = 0;
}

// NON_MATCHING: register allocation and branch layout differ; the same part state changes are
// performed.
bool ScreenMiniGame::openPart(s32 part, bool use_loop_anim) {
    if (!isOpened())
        open(static_cast<eui::Screen::OpenOption>(1));

    if (isOtherCounterScreenOpenMaybe(-1)) {
        for (s32 i = 0; i < sCounterParts.size(); ++i) {
            if (sCounterParts[i] == part)
                return false;
        }
    }

    if (part == Part_NewRecord) {
        nn::ui2d::Pane* pane = findPaneByName(mPartLayouts[Part_NewRecord], "N_Capture_00");
        if (pane)
            reinterpret_cast<nn::ui2d::PaneView*>(pane)->mRequestCapture = 1;
    } else if (part == Part_Timer) {
        if (mTimerMoveAnim)
            mTimerMoveAnim->StopAtMin();
        if (mTimerStateAnim)
            mTimerStateAnim->StopAtMin();
    } else if (static_cast<u32>(part) > Part_NewRecord) {
        return false;
    }

    eui::LayoutEx* layout = mPartLayouts[part];
    if (!layout)
        return false;

    if (layout->mAnimState != 0)
        return true;

    layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(use_loop_anim ? 1 : 0),
                               true);
    return true;
}

bool ScreenMiniGame::closePart(s32 part) {
    mOpenPartMask &= ~(1 << part);
    if (static_cast<u32>(part) > Part_NewRecord)
        return false;

    eui::LayoutEx* layout = mPartLayouts[part];
    if (!layout)
        return false;

    if (layout->mAnimState == 2)
        layout->startAnimCloseImpl_(false, false);
    return true;
}

bool ScreenMiniGame::isPartOpened(s32 part) const {
    if (static_cast<u32>(part) > Part_NewRecord)
        return false;

    const eui::LayoutEx* layout = mPartLayouts[part];
    if (!layout)
        return false;

    return layout->mAnimState == 2;
}

void ScreenMiniGame::playMoveAnim() {
    if (mTimerMoveAnim)
        mTimerMoveAnim->PlayAuto(1.0f);
}

// NON_MATCHING: the stack slots chosen for the temporary flag key, the widget name and the
// formatted text differ; the same flag value is read and shown.
void ScreenMiniGame::setGolfCountKeyAndRefresh(const sead::SafeString& key) {
    mGolfCountKey = key;
    const s32 count = ksys::gdt::getS32ByKey(mGolfCountKey.getStringTop(), false);
    sead::FormatFixedSafeString<32> text("%d", count);
    setWidgetString(mPartLayouts[Part_Golf], "T_Num_00", text);
    mGolfCountPrev = count;
}

// NON_MATCHING: the stack slots chosen for the temporary flag key, the widget name and the
// formatted text differ; the same flag value is read and shown.
void ScreenMiniGame::setNumTargetsKeyAndRefresh(const sead::SafeString& key) {
    mNumTargetsKey = key;
    const s32 count = ksys::gdt::getS32ByKey(mNumTargetsKey.getStringTop(), false);
    sead::FormatFixedSafeString<32> text("%d", count);
    setWidgetString(mPartLayouts[Part_Target], "T_Num_00", text);
    mNumTargetsPrev = count;

    if (mNumTargetsModeAnim) {
        mNumTargetsModeAnim->Stop(
            mNumTargetsKey == "MiniGame_HorsebackArchery_BreakTargetNum" ? 1.0f : 0.0f);
    }
}

void ScreenMiniGame::setFlyDistanceKeyAndRefresh(const sead::SafeString& key) {
    mFlyDistanceKey = key;
    const f32 distance = ksys::gdt::getF32ByKey(mFlyDistanceKey, false);
    mFlyDistance = distance;
    const s32 meters = static_cast<s32>(distance);
    const s32 fraction = static_cast<s32>((distance - static_cast<f32>(meters)) * 10.0f);
    sead::FormatFixedSafeString<32> text("%d%s%1d", meters, getDecimalSeparator(0), fraction);
    setWidgetString(mPartLayouts[Part_Distance], "T_Num_00", text);
}

// NON_MATCHING: the stack slots chosen for the temporary flag key, the widget name and the
// formatted text differ; the same flag value is read and shown.
void ScreenMiniGame::setCheckPointKeyAndRefresh(const sead::SafeString& key) {
    mCheckPointKey = key;
    const s32 count = ksys::gdt::getS32ByKey(mCheckPointKey.getStringTop(), false);
    sead::FormatFixedSafeString<32> text("%d", count);
    setWidgetString(mPartLayouts[Part_CheckPoint], "T_Num_00", text);
    mCheckPointPrev = count;
}

// NON_MATCHING: the compiler emits a conditional select where the original branches; the same
// clamped frame is passed to Stop.
void ScreenMiniGame::setCheckPointAnimFrame(s32 frame) {
    if (!mCheckPointTypeAnim)
        return;

    const s32 frame_size = mCheckPointTypeAnim->GetFrameSize();
    f32 f = 0.0f;
    if (frame >= 0)
        f = sead::Mathf::min(static_cast<f32>(frame), static_cast<f32>(frame_size));

    mCheckPointTypeAnim->Stop(f);
}

// NON_MATCHING: the compiler emits a conditional select where the original branches; the same
// clamped frame is passed to Stop.
void ScreenMiniGame::setRaceResult(s32 result) {
    if (!mNewRecordTypeAnim)
        return;

    const s32 frame_size = mNewRecordTypeAnim->GetFrameSize();
    f32 frame = 0.0f;
    if (result >= 0)
        frame = sead::Mathf::min(static_cast<f32>(result), static_cast<f32>(frame_size));

    mNewRecordTypeAnim->Stop(frame);

    if (sead::Mathf::equalsEpsilon(frame, 0.0f))
        invokeSoundLink2Event_("mc_NewRecord");
    else
        invokeSoundLink2Event_("mc_ChallengeFailed");
}

}  // namespace uking::ui
