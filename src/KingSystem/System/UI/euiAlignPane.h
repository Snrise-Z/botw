#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class DrawInfo;
class ResPane;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace eui {

class LayoutEx;

/// A pane that aligns its children according to its "AlignOn" user data.
class AlignPane : public nn::ui2d::Pane {
public:
    AlignPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    AlignPane(const AlignPane& other, LayoutEx* layout);
    ~AlignPane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;

    u32 _dc;  // 0xdc
    u8 _e0;   // 0xe0
    u8 _e1;   // 0xe1
    u8 _e2;   // 0xe2
};
KSYS_CHECK_SIZE_NX150(AlignPane, 0xf0);

}  // namespace eui
