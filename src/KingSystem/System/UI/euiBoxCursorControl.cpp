#include "KingSystem/System/UI/euiBoxCursorControl.h"

#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_LayoutNameView.h>
#include <nn/ui2d/ui2d_Pane.h>

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiBoxCursorMgr.h"
#include "KingSystem/System/UI/euiButtonBase.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace eui {

namespace {

/// Compares two pane names up to the fixed maximum length of a pane name.
bool isNameEqual(const char* name, const char* other) {
    for (s32 i = 0; i < 64; ++i) {
        if (name[i] != other[i])
            return false;
        if (name[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace

BoxCursorControl::BoxCursorControl()
    : mTopLeftPane(nullptr), mTopRightPane(nullptr), mBottomLeftPane(nullptr),
      mBottomRightPane(nullptr), mActiveNode(nullptr), mReservedActiveNode(nullptr),
      mActiveNodePosition(sead::Vector2f::zero) {}

// NON_MATCHING: the draw target is zero-extended with a register move instead of an and; the
// registration call is identical.
BoxCursorControl::~BoxCursorControl() {
    Screen* screen = mLayout->mScreen;
    screen->getScreenMgr()->mBoxCursorMgr->registerControl(
        static_cast<DrawTarget>(screen->getDrawTarget()), nullptr);
}

const char* BoxCursorControl::getClassName() const {
    return "BoxCursorControl";
}

// NON_MATCHING: the draw target is zero-extended with a register move instead of an and; the pane
// lookups, the registration and the screen flag are identical.
void BoxCursorControl::initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    mLayout = layout;

    const char* name = src.FindFunctionalPaneName("TopLeft");
    mTopLeftPane = layout->GetPane()->FindPaneByName(name, true);

    name = src.FindFunctionalPaneName("TopRight");
    mTopRightPane = layout->GetPane()->FindPaneByName(name, true);

    name = src.FindFunctionalPaneName("BottomLeft");
    mBottomLeftPane = layout->GetPane()->FindPaneByName(name, true);

    name = src.FindFunctionalPaneName("BottomRight");
    mBottomRightPane = layout->GetPane()->FindPaneByName(name, true);

    Screen* screen = mLayout->mScreen;
    screen->getScreenMgr()->mBoxCursorMgr->registerControl(
        static_cast<DrawTarget>(screen->getDrawTarget()), this);
    mLayout->mScreen->mFlags |= Screen::Flag_DeferredUpdate;
}

// NON_MATCHING: the compiler keeps the draw target in a callee-saved register instead of a stack
// slot; the node selection, the direction move, the pane bound updates and the position capture
// are identical.
void BoxCursorControl::Update(f32) {
    Screen* screen = mLayout->mScreen;
    const s32 drawTarget = screen->getDrawTarget();
    BoxCursorMgr* mgr = screen->getScreenMgr()->mBoxCursorMgr;

    if ((mgr->mDrawTargetMask & (1 << drawTarget)) == 0)
        return;

    if (!mActiveNode || !mActiveNode->isMovable(static_cast<DrawTarget>(drawTarget)))
        selectActiveNode_();

    if (!mActiveNode) {
        mActiveNode = nullptr;
        screen->close(static_cast<Screen::CloseOption>(-1));
        return;
    }

    if (mReservedActiveNode) {
        if (mReservedActiveNode->isMovable(static_cast<DrawTarget>(drawTarget)))
            setActiveNode_(mReservedActiveNode);
        mReservedActiveNode = nullptr;
    }

    const s32 action = static_cast<s32>(mgr->mAction);
    if (action >= 3)
        moveNode_(static_cast<Direction>(action - 3));

    sead::BoundBox2f box;
    CalcPaneBoundBox(&box, *mActiveNode->mButton->getCursorPane());
    mActiveNode->mScreen->adjstBoxCursor(&box, mActiveNode);

    mTopLeftPane->SetPosition(nn::util::Float3{box.getMin().x, box.getMax().y, 0.0f});
    mTopRightPane->SetPosition(nn::util::Float3{box.getMax().x, box.getMax().y, 0.0f});
    mBottomLeftPane->SetPosition(nn::util::Float3{box.getMin().x, box.getMin().y, 0.0f});
    mBottomRightPane->SetPosition(nn::util::Float3{box.getMax().x, box.getMin().y, 0.0f});

    mActiveNode->getPosition(&mActiveNodePosition);
}

// NON_MATCHING: the incoming draw target is not masked to 32 bits before the virtual call, so the
// function is one instruction shorter; the selection call is identical.
void BoxCursorControl::updateActiveNode(DrawTarget target) {
    if (mActiveNode && mActiveNode->isMovable(target))
        return;

    selectActiveNode_();
}

void BoxCursorControl::setActiveNode_(const BoxCursorNode* node) {
    const BoxCursorNode* old = mActiveNode;
    mActiveNode = const_cast<BoxCursorNode*>(node);

    if (old && old != node)
        old->mButton->InactivateByBoxCursor();

    if (node) {
        node->getPosition(&mActiveNodePosition);
        node->mScreen->mBoxCursorNode = const_cast<BoxCursorNode*>(node);
        if (old != node)
            node->mButton->ActivateByBoxCursor();
    }
}

// NON_MATCHING: the route lookup, the movable test and the activation are scheduled using
// different registers and the draw target is copied rather than masked; the logic is identical.
void BoxCursorControl::moveNode_(Direction direction) {
    const s32 index = static_cast<u32>(direction) < 4 ? static_cast<s32>(direction) : 0;
    BoxCursorNode* node = mActiveNode->mRouteNodes[index];

    if (node == nullptr) {
        node = getNodeByDirection_(direction);
        if (node == nullptr)
            return;
    } else if (node == mActiveNode) {
        return;
    } else {
        Screen* screen = mLayout->mScreen;
        if (!node->isMovable(static_cast<DrawTarget>(screen->getDrawTarget())))
            return;
    }

    node->mScreen->mButtonStateChanged = 1;
    setActiveNode_(node);
}

// NON_MATCHING: the decided flag is set and cleared into different registers and the draw target
// is copied rather than masked; the button state change is identical.
void BoxCursorControl::decideNode(bool flag) {
    if (!mActiveNode)
        return;

    Screen* screen = mLayout->mScreen;
    if (!mActiveNode->isDecidable(static_cast<DrawTarget>(screen->getDrawTarget()), flag))
        return;

    AnimButton* button = mActiveNode->mButton;
    button->Down();
    if (flag)
        button->mFlags |= ButtonBase::Flag_Decided;
    else
        button->mFlags &= ~ButtonBase::Flag_Decided;
}

void BoxCursorControl::clearActiveAndReservedActiveNode(const BoxCursorNode* node) {
    if (mActiveNode == node) {
        mActiveNode = nullptr;
        if (node)
            node->mButton->InactivateByBoxCursor();
    }

    if (mReservedActiveNode == node)
        mReservedActiveNode = nullptr;
}

// NON_MATCHING: the screen loops iterate the enabled screen indices directly instead of scanning
// for the first and last enabled index, and the shared activation call is kept out of line; the
// per-screen node checks and the closest-node search are identical.
void BoxCursorControl::selectActiveNode_() {
    Screen* screen = mLayout->mScreen;
    ScreenMgr* mgr = screen->getScreenMgr();
    const s32 drawTarget = screen->getDrawTarget();

    if (mReservedActiveNode) {
        BoxCursorNode* node = mReservedActiveNode;
        mReservedActiveNode = nullptr;
        if (node->isMovable(static_cast<DrawTarget>(drawTarget))) {
            setActiveNode_(node);
            return;
        }
    }

    for (s32 i = 0; i < mgr->mNumRenderTypes; ++i) {
        if (mgr->mRenderTypes[i] < 0)
            continue;

        Screen* other = mgr->mScreens[i];
        if (other->getDrawTarget() != drawTarget)
            continue;

        if (other->mBoxCursorNode != nullptr &&
            other->mBoxCursorNode->isMovable(static_cast<DrawTarget>(drawTarget))) {
            setActiveNode_(other->mBoxCursorNode);
            return;
        }

        if (other->mReservedBoxCursorNode != nullptr &&
            other->mReservedBoxCursorNode->isMovable(static_cast<DrawTarget>(drawTarget))) {
            setActiveNode_(other->mReservedBoxCursorNode);
            return;
        }
    }

    BoxCursorNode* node = nullptr;
    f32 min_distance = sead::Mathf::maxNumber();
    for (s32 i = 0; i < mgr->mNumRenderTypes; ++i) {
        if (mgr->mRenderTypes[i] < 0)
            continue;

        Screen* other = mgr->mScreens[i];
        for (auto it = other->mBoxCursorNodes.begin(); it != other->mBoxCursorNodes.end(); ++it) {
            BoxCursorNode* candidate = &*it;
            if (!candidate->isMovable(static_cast<DrawTarget>(drawTarget)))
                continue;

            sead::Vector2f pos;
            candidate->getPosition(&pos);
            const f32 dx = mActiveNodePosition.x - pos.x;
            const f32 dy = mActiveNodePosition.y - pos.y;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy);
            if (distance < min_distance) {
                node = candidate;
                min_distance = distance;
            }
        }
    }

    setActiveNode_(node);
}

Screen* BoxCursorControl::getActiveNodeScreen() {
    if (!mActiveNode)
        return nullptr;
    return mActiveNode->mScreen;
}

bool BoxCursorControl::isEqualActiveNodePartsLayoutName(
    const sead::SafeStringBase<char>& name) const {
    if (!mActiveNode || !mActiveNode->mButton)
        return false;

    LayoutEx* layout = mActiveNode->mButton->getLayout();
    if (!layout)
        return false;

    return isNameEqual(name.cstr(),
                       reinterpret_cast<const nn::ui2d::LayoutNameView*>(layout)->mName);
}

// NON_MATCHING: the screen loops iterate the enabled screen indices directly instead of scanning
// for the first and last enabled index; the angle wrap and the closest-node search are identical.
BoxCursorNode* BoxCursorControl::getNodeByDirection_(Direction direction) {
    Screen* screen = mLayout->mScreen;
    const s32 drawTarget = screen->getDrawTarget();
    ScreenMgr* mgr = screen->getScreenMgr();

    Screen* base_screen = screen;
    if (mActiveNode)
        base_screen = mActiveNode->mScreen;
    const f32 angle_threshold = base_screen->mBoxCursorAngleThreshold;

    const f32 pi = sead::Mathf::pi();
    const f32 two_pi = 2.0f * pi;

    BoxCursorNode* result = nullptr;
    f32 min_distance = sead::Mathf::maxNumber();

    for (s32 i = 0; i < mgr->mNumRenderTypes; ++i) {
        if (mgr->mRenderTypes[i] < 0)
            continue;

        Screen* other = mgr->mScreens[i];
        for (auto it = other->mBoxCursorNodes.begin(); it != other->mBoxCursorNodes.end(); ++it) {
            BoxCursorNode* node = &*it;
            if (!node->isMovable(static_cast<DrawTarget>(drawTarget)))
                continue;
            if (node == mActiveNode)
                continue;

            sead::Vector2f pos;
            node->getPosition(&pos);
            sead::Vector2f dir(pos.x - mActiveNodePosition.x, pos.y - mActiveNodePosition.y);
            dir.normalize();

            const f32 angle = sead::Mathf::atan2(dir.y, dir.x);
            const f32 want_angle = GetRadAngleOfDirection(direction);
            f32 diff = want_angle - angle;
            diff -= sead::Mathf::floor(diff * (1.0f / two_pi)) * two_pi;
            if (diff >= two_pi)
                diff = 0.0f;
            if (diff >= pi)
                diff -= two_pi;
            if (diff <= 0.0f)
                diff = -diff;

            if (diff < angle_threshold) {
                const f32 dx = mActiveNodePosition.x - pos.x;
                const f32 dy = mActiveNodePosition.y - pos.y;
                const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy);
                if (distance < min_distance) {
                    result = node;
                    min_distance = distance;
                }
            }
        }
    }

    return result;
}

}  // namespace eui
