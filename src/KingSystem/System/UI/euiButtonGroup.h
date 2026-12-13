#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

// Declaration for the (not yet decompiled) eui button group that manages a screen's buttons.

namespace eui {

class ButtonGroup {
public:
    ButtonGroup();
    virtual ~ButtonGroup();

    virtual void Update(const sead::Vector2f* pointer, bool trig, bool release, bool repeat);

    void SetTouchDevice(bool touch_device);
};

}  // namespace eui
