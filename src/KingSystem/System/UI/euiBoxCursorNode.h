#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

class AnimButton;
class Screen;

/// The render target a screen (and therefore a box cursor node) belongs to.
SEAD_ENUM(DrawTarget, Tv, Drc)

/// Direction of a box cursor move, in the order the route node array is laid out.
enum class Direction : s32 {
    Up = 0,
    Down = 1,
    Left = 2,
    Right = 3,
};

/// Returns the angle (in radians) that points in the given direction.
f32 GetRadAngleOfDirection(Direction direction);

/// A single node of the box cursor route network owned by a screen.
class BoxCursorNode {
public:
    SEAD_RTTI_BASE(BoxCursorNode)

    BoxCursorNode();
    virtual ~BoxCursorNode();

    virtual void initialize(AnimButton* button, Screen* screen);
    virtual bool isMovable(DrawTarget target) const;
    virtual bool isDecidable(DrawTarget target, bool require_repeat) const;

    void eraseNodeFromRouteNodes(const BoxCursorNode* node);
    void getPosition(sead::Vector2f* pos) const;

    sead::ListNode mListNode;       // 0x08
    AnimButton* mButton;            // 0x18
    Screen* mScreen;                // 0x20
    BoxCursorNode* mRouteNodes[4];  // 0x28
};
KSYS_CHECK_SIZE_NX150(BoxCursorNode, 0x48);

}  // namespace eui
