#include "KingSystem/System/UI/euiRootPane.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

namespace eui {

RootPane::RootPane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args)
    : Pane(res, args), mRootLayout(args.mRootLayout) {}

RootPane::RootPane(const RootPane& other, LayoutEx* layout) : Pane(other), mRootLayout(layout) {}

}  // namespace eui
