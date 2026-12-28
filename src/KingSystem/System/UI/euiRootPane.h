#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

class LayoutEx;

/// The pane at the root of a layout; it remembers the layout that owns it.
class RootPane : public nn::ui2d::Pane {
public:
    RootPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    RootPane(const RootPane& other, LayoutEx* layout);
    ~RootPane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

private:
    nn::ui2d::Layout* mRootLayout;  // 0xe0
    u64 _e8;            // 0xe8
};
KSYS_CHECK_SIZE_NX150(RootPane, 0xf0);

}  // namespace eui
