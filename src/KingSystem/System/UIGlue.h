#pragma once

#include <prim/seadSafeString.h>

namespace ksys::ui {

int getPorchNum(const sead::SafeString& name);
int getItemValue(const sead::SafeString& name);
void initRupeeCounter();
bool isRupeeCounterActive();
void applyScreenFade(float progress);

/// Returns the number of vacant slots in the player's item pouch.
int checkVacancyItem();

}  // namespace ksys::ui
