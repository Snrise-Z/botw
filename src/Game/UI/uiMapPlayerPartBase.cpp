#include "Game/UI/uiMapPlayerPartBase.h"

#include "KingSystem/System/UI/euiUniteButton.h"

namespace uking::ui {

MapPlayerPartBase::MapPlayerPartBase(eui::LayoutEx* owner) : PartBase(owner) {}

void MapPlayerPartBase::setButtonActive(bool active) {
    if (mButton)
        mButton->SetActive(active);
}

bool MapPlayerPartBase::isButtonActive() const {
    if (!mButton)
        return false;

    return mButton->IsActive();
}

}  // namespace uking::ui
