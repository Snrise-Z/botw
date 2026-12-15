#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::ui {

int getPorchNum(const sead::SafeString& name);
int getItemValue(const sead::SafeString& name);
void initRupeeCounter();
bool isRupeeCounterActive();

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

}  // namespace ksys::ui
