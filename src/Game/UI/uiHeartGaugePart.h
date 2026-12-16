#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class HeartGauge;

/// The heart gauge shown on the main screen. It owns the actual gauge object.
class HeartGaugePart {
public:
    HeartGaugePart();
    virtual ~HeartGaugePart();

    /// Creates the gauge from @a layout. The body (0x7100935f98) has not been decompiled yet.
    void init(sead::Heap* heap, eui::LayoutEx* layout);

    /// Not decompiled yet; only the signatures used by ScreenMainScreen are declared.
    void update();
    void refresh(f32 value, bool arg);
    void open(bool arg);
    void close(bool arg);
    bool isOpened() const;

    HeartGauge* mGauge;      // 0x08
    const void* mSomething;  // 0x10
    /// Set once the gauge has been created and configured.
    bool mInitialized;  // 0x18

private:
    u8 _19[0x38 - 0x19];  // 0x19
};
KSYS_CHECK_SIZE_NX150(HeartGaugePart, 0x38);

}  // namespace uking::ui
