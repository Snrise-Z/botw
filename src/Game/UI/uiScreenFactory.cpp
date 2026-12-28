#include "Game/UI/uiScreenFactory.h"

#include "KingSystem/System/UI/euiBoxCursorNode.h"

namespace ksys::ui {
const char* getScreenName(u32 id);
}  // namespace ksys::ui

namespace uking::ui {

ScreenFactory::~ScreenFactory() = default;

const char* ScreenFactory::getName(s32 id) {
    return ksys::ui::getScreenName(u32(id < 98 ? id : 98));
}

s32 ScreenFactory::getCount() {
    return 99;
}

eui::DrawTarget ScreenFactory::getDrawTarget(u8 render_type) {
    return render_type > 1 ? eui::DrawTarget::Drc : eui::DrawTarget::Tv;
}

}  // namespace uking::ui
