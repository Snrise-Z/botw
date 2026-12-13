#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace eui {

class BoxCursorNode;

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
};

}  // namespace eui
