#include "Game/UI/uiShopBtnList5ListControl.h"

#include "Game/UI/UiShopMgr.h"

namespace uking::ui {

ShopBtnList5ListControl::~ShopBtnList5ListControl() = default;

void ShopBtnList5ListControl::onCursorSettled() {
    UiShopMgr::instance()->applyHorseGearSelection();
}

}  // namespace uking::ui
