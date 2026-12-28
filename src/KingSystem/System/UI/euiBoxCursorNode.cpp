#include "KingSystem/System/UI/euiBoxCursorNode.h"

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

BoxCursorNode::BoxCursorNode() : mButton(nullptr), mScreen(nullptr), mRouteNodes{} {}

BoxCursorNode::~BoxCursorNode() = default;

void BoxCursorNode::initialize(AnimButton* button, Screen* screen) {
    mButton = button;
    mScreen = screen;
    if (screen)
        screen->mBoxCursorNodes.pushBack(this);
}

void BoxCursorNode::eraseNodeFromRouteNodes(const BoxCursorNode* node) {
    for (auto& route : mRouteNodes) {
        if (route == node)
            route = nullptr;
    }
}

bool BoxCursorNode::isMovable(DrawTarget target) const {
    const auto* screen = mScreen;
    if (!screen->isOpened() || !(screen->getButtonGroup()->mFlags & ButtonGroup::Flag_InputEnabled))
        return false;
    if (!mButton->IsActive())
        return false;
    return static_cast<s32>(screen->getDrawTarget()) == static_cast<s32>(target);
}

// NON_MATCHING: The compiler loads the owning screen before spilling the draw target instead
// of immediately afterwards. The same screen is used for both button group checks.
bool BoxCursorNode::isDecidable(DrawTarget target, bool require_repeat) const {
    const auto* screen = mScreen;
    if (!BoxCursorNode::isMovable(target))
        return false;
    if (require_repeat && !(mButton->mFlags & ButtonBase::Flag_RepeatOn))
        return false;
    return !screen->getButtonGroup()->IsExistExcludingDown();
}

}  // namespace eui
