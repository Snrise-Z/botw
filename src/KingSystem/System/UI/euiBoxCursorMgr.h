#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

class BoxCursorControl;
class ScreenMgr;

/// Manages the on-screen box cursor. Declared here only for the members that
/// uking::ui::SlideObject uses; the implementation is not decompiled yet.
class BoxCursorMgr {
public:
    enum class Action : s32;

    SEAD_RTTI_BASE(BoxCursorMgr)

    virtual ~BoxCursorMgr();

    virtual void setAction(Action action);
    virtual void moveBoxCursor(const BoxCursorNode* node);
    virtual void updateDrawTarget(DrawTarget target);
    virtual void update();

    /// Registers (or, with a null control, unregisters) the box cursor control used for a target.
    void registerControl(DrawTarget target, BoxCursorControl* control);

    ScreenMgr* mScreenMgr;  // 0x08
    Action mAction;         // 0x10
    u8 mDrawTargetMask;     // 0x14
    u8 _15[0x28 - 0x15];    // 0x15
};
KSYS_CHECK_SIZE_NX150(BoxCursorMgr, 0x28);

}  // namespace eui
