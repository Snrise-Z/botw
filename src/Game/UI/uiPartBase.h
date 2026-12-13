#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/uiControl.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Base class of the individual UI parts that make up a screen.
class PartBase : public ksys::ui::Control {
public:
    NN_RUNTIME_TYPEINFO(ksys::ui::Control)

    explicit PartBase(eui::LayoutEx* owner);
    ~PartBase() override = default;

private:
    u64 _128;  // 0x128
};
KSYS_CHECK_SIZE_NX150(PartBase, 0x130);

}  // namespace uking::ui
