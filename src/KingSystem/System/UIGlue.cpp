#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

void* sShowRupeeCountScreen = nullptr;
void (*sRequestRupeeScreenCountMode)() = nullptr;
bool (*sIsRupeeScreenAddingRupee)() = nullptr;
void* sTriggerRupeeCountScreen = nullptr;
void* sCheckWeaponFreeSlotImpl = nullptr;
void* sIncreasePouchNumImpl = nullptr;
int (*sCheckVacancyItemImpl)() = nullptr;
int (*sGetItemValueImpl)(const sead::SafeString&) = nullptr;
void* sGetPorchNum = nullptr;
int (*sGetPorchNumImpl)(const sead::SafeString&) = nullptr;
void* sShowQuestStarted = nullptr;
void* sShowQuestStepUpdated = nullptr;
void* sShowQuestCompleted = nullptr;
void* sIsQuestNameOpening = nullptr;
void* sSetWasMenuEverOpened = nullptr;
void* sFindDungeonNameForPositionImpl = nullptr;
void* sClearPouchCursor = nullptr;
void* sOpenMenuTab = nullptr;
void* sMarkGuideSeen = nullptr;
void* sCheckSomeFlagImpl = nullptr;
void* sIsUiMenuModeActive = nullptr;
void* sRequestPouchMenuOpen = nullptr;
void* sRequestItemMenuOpen = nullptr;
void* sCalcFrame = nullptr;
void* sAdvanceMenuCloseState = nullptr;
void* sCreateAndLoadScreenIfNeededImpl = nullptr;
void* sIsScreenInStageUnloadListImpl = nullptr;
void* sIsResidentScreenImplMaybe = nullptr;
void* sSetPauseState = nullptr;
void* sIsUiManagerPaused = nullptr;
void* sSetScreensUpdateEnabled = nullptr;
void* sGetCookEffectItemNameMessage = nullptr;
void* sIsDebugBoardInactiveMaybe = nullptr;
void* sStopEventDemoMaybe = nullptr;
void* sEncodeScreenshotJpeg = nullptr;
void* sClearUiControllerInputMaybe = nullptr;
void* sControllerDebugDisplay = nullptr;
void* sSetOpTextScreenTextType = nullptr;
void* sCloseFadeStatusScreenImpl = nullptr;
void* sSetErrorViewerOpen = nullptr;
void* sIsStableNpcOrHorseGodActor = nullptr;
void* sLoadHorseLayoutAndColorInfoImpl = nullptr;
bool (*sLoadHorseLayoutResImpl)() = nullptr;
void* sHasHorseLayoutLoadFailureImpl = nullptr;
void* sUnloadHorseLayoutImpl = nullptr;
void* sIsChallengeWinOpeningOrOpened = nullptr;
void* sIsCameraRuneInUse = nullptr;
void* sOpenOrCloseScreen83ImplMaybe = nullptr;

void initRupeeCounter() {
    if (sRequestRupeeScreenCountMode)
        sRequestRupeeScreenCountMode();
}

bool isRupeeCounterActive() {
    return sIsRupeeScreenAddingRupee && sIsRupeeScreenAddingRupee();
}

int checkVacancyItem() {
    return sCheckVacancyItemImpl ? sCheckVacancyItemImpl() : 0;
}

int getItemValue(const sead::SafeString& name) {
    return sGetItemValueImpl ? sGetItemValueImpl(name) : 0;
}

int getPorchNum(const sead::SafeString& name) {
    return sGetPorchNumImpl ? sGetPorchNumImpl(name) : 0;
}

bool loadHorseLayoutRes() {
    return sLoadHorseLayoutResImpl && sLoadHorseLayoutResImpl();
}

}  // namespace ksys::ui
