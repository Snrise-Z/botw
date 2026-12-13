#pragma once

#include "KingSystem/System/UI/euiScreen.h"

namespace sead {
class Heap;
}

namespace ksys::ui {

class TagProcessor;

class ScreenBase : public eui::Screen {
    SEAD_RTTI_OVERRIDE(ScreenBase, eui::Screen)

public:
    ScreenBase();

    virtual TagProcessor* doCreateTagProcessor_(sead::Heap* heap);
};

}  // namespace ksys::ui
