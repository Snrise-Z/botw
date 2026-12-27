#include "Game/UI/uiScreenTime.h"

#include "Game/UI/uiUtils.h"

namespace uking::ui {

void formatTimeString(sead::BufferedSafeString& out);

static const sead::SafeString sLayoutName("Time_00");
static const sead::SafeString sTimeWidget("T_Time_00");

const char* ScreenTime::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenTime::onUpdate() {
    sead::FixedSafeString<128> time;
    formatTimeString(time);
    if (mDisplayedTime != time) {
        setWidgetString(mLayout, sTimeWidget, time);
        mDisplayedTime.copy(time);
    }
}

}  // namespace uking::ui
