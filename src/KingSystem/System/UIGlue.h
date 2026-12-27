#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::ui {

int getPorchNum(const sead::SafeString& name);
int getItemValue(const sead::SafeString& name);
void initRupeeCounter();
bool isRupeeCounterActive();
bool loadHorseLayoutRes();

/// Calls the UI handler that makes the rupee counter appear. The original symbol is unnamed.
void callRupeeCounterAppear();
/// Calls the UI handler that sets whether the rupee counter is visible. The original symbol is
/// unnamed.
void callSetRupeeCounterVisible(bool visible);

void applyScreenFade(float progress);

/// Fills out @p name with the name of the dungeon that contains the position @p pos,
/// if any. @p x is the search distance.
void callFindDungeonNameForPosition(f32 x, sead::SafeString* name, const sead::Vector3f& pos);

/// Returns the number of vacant slots in the player's item pouch.
int checkVacancyItem();

/// Shows or hides the loading/saving icon.
void showLoadSaveIcon(bool visible);

/// Returns whether the pause menu is currently open, in which case gameplay actors must not be
/// updated. The original symbol is unnamed; only the behaviour is known.
bool isPauseMenuOpen();

/// Returns whether a fade demo screen or a fade screen is currently open.
bool isFadeDemoOrFadeScreenOpened();

// The functions above only dispatch to the corresponding uking::ui function through one of the
// function pointers below. They are registered by uking::ui::Manager::init so that the ksys layer
// does not need to depend on the uking::ui headers.

extern void* sShowRupeeCountScreen;
extern void (*sRequestRupeeScreenCountMode)();
extern bool (*sIsRupeeScreenAddingRupee)();
extern void* sTriggerRupeeCountScreen;
extern void* sCheckWeaponFreeSlotImpl;
extern void* sIncreasePouchNumImpl;
extern int (*sCheckVacancyItemImpl)();
extern int (*sGetItemValueImpl)(const sead::SafeString&);
extern void* sGetPorchNum;
extern int (*sGetPorchNumImpl)(const sead::SafeString&);
extern void* sShowQuestStarted;
extern void* sShowQuestStepUpdated;
extern void* sShowQuestCompleted;
extern void* sIsQuestNameOpening;
extern void* sSetWasMenuEverOpened;
extern void* sFindDungeonNameForPositionImpl;
extern void* sClearPouchCursor;
extern void* sOpenMenuTab;
extern void* sMarkGuideSeen;
extern void* sCheckSomeFlagImpl;
extern void* sIsUiMenuModeActive;
extern void* sRequestPouchMenuOpen;
extern void* sRequestItemMenuOpen;
extern void* sCalcFrame;
extern void* sAdvanceMenuCloseState;
extern void* sCreateAndLoadScreenIfNeededImpl;
extern void* sIsScreenInStageUnloadListImpl;
extern void* sIsResidentScreenImplMaybe;
extern void* sSetPauseState;
extern void* sIsUiManagerPaused;
extern void* sSetScreensUpdateEnabled;
extern void* sGetCookEffectItemNameMessage;
extern void* sIsDebugBoardInactiveMaybe;
extern void* sStopEventDemoMaybe;
extern void* sEncodeScreenshotJpeg;
extern void* sClearUiControllerInputMaybe;
extern void* sControllerDebugDisplay;
extern void* sSetOpTextScreenTextType;
extern void* sCloseFadeStatusScreenImpl;
extern void* sSetErrorViewerOpen;
extern void* sIsStableNpcOrHorseGodActor;
extern void* sLoadHorseLayoutAndColorInfoImpl;
extern bool (*sLoadHorseLayoutResImpl)();
extern void* sHasHorseLayoutLoadFailureImpl;
extern void* sUnloadHorseLayoutImpl;
extern void* sIsChallengeWinOpeningOrOpened;
extern void* sIsCameraRuneInUse;
extern void* sOpenOrCloseScreen83ImplMaybe;

}  // namespace ksys::ui
