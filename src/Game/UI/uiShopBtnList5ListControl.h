#pragma once

#include "Game/UI/uiSlideObject.h"

namespace uking::ui {

/// The five-slot button list of the shop screen. It applies the horse gear selection once the
/// cursor settles on an entry.
class ShopBtnList5ListControl : public SlideObject {
    NN_RUNTIME_TYPEINFO(SlideObject)

public:
    ~ShopBtnList5ListControl() override;

    void onCursorSettled() override;
};

}  // namespace uking::ui
