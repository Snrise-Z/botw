#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class ResPane;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace eui {

class LayoutEx;

/// The root pane of a layout.
class RootPane : public nn::ui2d::Pane {
public:
    RootPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    RootPane(const RootPane& other, LayoutEx* layout);
    ~RootPane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    LayoutEx* mLayout;  // 0xe0
};
KSYS_CHECK_SIZE_NX150(RootPane, 0xf0);

}  // namespace eui
