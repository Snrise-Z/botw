#pragma once

#include <nn/ui2d/ui2d_ControlSrc.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

class LayoutEx;

/// A control that draws a gauge over a traced path.
class TraceGaugeControl : public ControlBase {
public:
    TraceGaugeControl();
    ~TraceGaugeControl() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    void initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    void Update(f32) override;

private:
    u8 _28[0x48];  // 0x28
};
KSYS_CHECK_SIZE_NX150(TraceGaugeControl, 0x70);

}  // namespace eui
