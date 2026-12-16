#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class ControllerBase;
template <typename T>
class SafeStringBase;
}  // namespace sead

namespace eui {

class BoxCursorControl;
class Screen;
class ScreenMgr;

/// Manages the box cursor, one control per render target.
class BoxCursorMgr {
public:
    /// What the box cursor should do this frame.
    enum class Action : s32 {
        None = 0,
        /// The decide button was pressed once.
        Decide = 1,
        /// The decide button repeated while it was held.
        RepeatDecide = 2,
        MoveUp = 3,
        MoveDown = 4,
        MoveLeft = 5,
        MoveRight = 6,
    };

    SEAD_RTTI_BASE(BoxCursorMgr)

    BoxCursorMgr();
    virtual ~BoxCursorMgr();

    virtual void setAction(Action action);
    virtual void moveBoxCursor(const BoxCursorNode* node);
    virtual void updateDrawTarget(DrawTarget target);
    virtual void update();

    /// Registers (or, with a null control, unregisters) the box cursor control used for a target.
    void registerControl(DrawTarget target, BoxCursorControl* control);
    /// Enables or disables the box cursor for a target.
    void setEnable(DrawTarget target, bool enable);
    /// Derives the action from the controller's buttons and applies it.
    void setActionWithController(const sead::ControllerBase* controller);
    /// Returns the screen of the target's active box cursor node, if any.
    Screen* getActiveNodeScreen(DrawTarget target);
    /// Whether the target's active node belongs to a parts layout with the given name.
    bool isEqualActiveNodePartsLayoutName(DrawTarget target,
                                          const sead::SafeStringBase<char>& name) const;
    /// Removes the node from every screen's route nodes and from both cursor controls.
    void eraseNodeLinks(const BoxCursorNode* node);

    ScreenMgr* mScreenMgr;           // 0x08
    Action mAction;                  // 0x10
    u8 mDrawTargetMask;              // 0x14
    u8 _15[0x18 - 0x15];             // 0x15
    BoxCursorControl* mControls[2];  // 0x18
};
KSYS_CHECK_SIZE_NX150(BoxCursorMgr, 0x28);

}  // namespace eui
