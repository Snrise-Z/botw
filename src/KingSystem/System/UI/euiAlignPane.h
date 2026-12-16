#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

class LayoutEx;

/// A pane that aligns the panes referenced by its user data before they are drawn.
class AlignPane : public nn::ui2d::Pane {
public:
    AlignPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    AlignPane(const AlignPane& other, LayoutEx* layout);
    ~AlignPane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;

private:
    u8 _e0;               // 0xe0
    u8 mPrepared;         // 0xe1
    u8 _e2;               // 0xe2
    u8 _e3[0xf0 - 0xe3];  // 0xe3
};
KSYS_CHECK_SIZE_NX150(AlignPane, 0xf0);

}  // namespace eui
