#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

class BoxCursorNode;
class ScreenMgr;

/// Manages the on-screen box cursor. Declared here only for the members that
/// uking::ui::SlideObject uses; the implementation is not decompiled yet.
class BoxCursorMgr {
public:
    enum class Action : s32;
    enum class DrawTarget : s32;

    SEAD_RTTI_BASE(BoxCursorMgr)

    virtual ~BoxCursorMgr();

    virtual void setAction(Action action);
    virtual void moveBoxCursor(const BoxCursorNode* node);
    virtual void updateDrawTarget(DrawTarget target);
    virtual void update();

    ScreenMgr* mScreenMgr;  // 0x08
    u8 _10[0x18];           // 0x10
};
KSYS_CHECK_SIZE_NX150(BoxCursorMgr, 0x28);

}  // namespace eui
