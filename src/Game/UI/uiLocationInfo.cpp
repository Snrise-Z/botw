#include "Game/UI/uiLocationInfo.h"

namespace uking::ui {

void LocationInfo::reset() {
    mShowLevel = -1;
    mMessageId = nullptr;
    mTranslation.set(0.0f, 0.0f, 0.0f);
}

}  // namespace uking::ui
