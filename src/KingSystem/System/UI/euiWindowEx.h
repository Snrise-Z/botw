#pragma once

#include <nn/ui2d/ui2d_Window.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Extended window with the pane interface used by the dynamic-capture filters.
class WindowEx : public nn::ui2d::Window {
public:
    WindowEx(const nn::ui2d::ResWindow* res, const nn::ui2d::ResWindow* res2,
             const nn::ui2d::BuildArgSet& args);
    WindowEx(const WindowEx& other);
    ~WindowEx() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Window)
};
KSYS_CHECK_SIZE_NX150(WindowEx, 0x138);

}  // namespace eui
