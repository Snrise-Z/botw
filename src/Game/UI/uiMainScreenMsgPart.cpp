#include "Game/UI/uiMainScreenMsgPart.h"

#include <container/seadBuffer.h>
#include <prim/seadScopedLock.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

// The layout message ids of the main screen, indexed by message type.
static sead::Buffer<sead::SafeString> sMessageIds;

namespace {

/// Returns true if the two message types are the same, treating 12/13 as aliases of 8/9.
bool isSameMessageType(s32 lhs, s32 rhs) {
    if (lhs == 12)
        lhs = 8;
    else if (lhs == 13)
        lhs = 9;

    if (rhs == 12)
        rhs = 8;
    else if (rhs == 13)
        rhs = 9;

    return lhs == rhs;
}

/// Returns true if the message type identifies a persistent message.
bool isPersistentMessageType(s32 type) {
    const u32 rel = static_cast<u32>(type - 8);
    if (rel >= 6u)
        return false;
    // The original masks the shift amount even though the range is already known.
    return ((0x37u >> (rel & 0x3fu)) & 1u) != 0;
}

}  // namespace

// NON_MATCHING: codegen only: the fixed object list places its storage four bytes later than the
// original (the original's sead::ObjList has no padding after its capacity field), so the
// free-list nodes are initialised at slightly different offsets.
MainScreenMsgPart::MainScreenMsgPart(eui::LayoutEx* owner) : PartBase(owner), mTimer(1.0f) {}

MainScreenMsgPart::~MainScreenMsgPart() = default;

void MainScreenMsgPart::init() {
    mMessageQueue.clear();
    initDurationTimerSeconds(&mTimer, 3.0f);
}

// NON_MATCHING: codegen only: clang tests the display state in the opposite order, prints the
// first timer check as a signed float comparison instead of an unsigned one and lowers the
// queue-size test as an upper-bound compare against zero.
void MainScreenMsgPart::update() {
    if (!isEventPlaying()) {
        mMessageFlag = 0;
    } else if (mMessageFlag == 0) {
        mMessageQueue.clear();
        mDisplayState = 0;
        mMessageType = -1;
        mText.clear();
        mMessageFlag = 0;
        resetDurationTimer(&mTimer);
        Control::requestClose(true);
        return;
    }

    if (mDisplayState == 2) {
        displayQueuedMessage();
    } else if (mDisplayState == 1) {
        mDisplayState = 2;
    }

    if (mState != 7)
        return;

    bool ended;
    if (mMessageType == 0x2e) {
        const f32 progress = getDurationTimerProgressRate(&mTimer);
        if (progress > 0.01f || progress < -0.01f)
            ended = true;
        else
            ended = updateDurationTimerAndCheckEnded(&mTimer);
    } else {
        ended = updateDurationTimerAndCheckEnded(&mTimer);
    }

    if (mMessageQueue.size() < 1) {
        if (!ended)
            return;

        mMessageQueue.clear();
        mDisplayState = 0;
        mMessageType = -1;
        mText.clear();
        mMessageFlag = 0;
        resetDurationTimer(&mTimer);
        Control::requestClose(true);
        return;
    }

    if (ended || getDurationTimerProgressRate(&mTimer) >= 0.33333334f) {
        Control::requestClose(false);
        Control::requestOpen(true);
        displayQueuedMessage();
    }
}

bool MainScreenMsgPart::requestOpen(bool param) {
    if (mMessageQueue.size() < 1)
        return false;

    auto* msg = mMessageQueue.front();
    if (!msg)
        return false;

    const s32 state = mState;
    const u32 rel_state = static_cast<u32>(state - 2);
    if (state == 0 || (rel_state <= 4u && (rel_state & 1u) == 0)) {
        const bool result = Control::requestOpen(param);
        displayQueuedMessage();
        return result;
    }

    const s32 queued = msg->mType;
    if (isSameMessageType(mMessageType, queued)) {
        if (isPersistentMessageType(queued))
            return false;

        resetDurationTimer(&mTimer);
        mMessageQueue.erase(msg);
        if (mMessageType == 0x2e)
            return false;
    } else {
        displayQueuedMessage();
    }

    Control::requestClose(false);
    return Control::requestOpen(param);
}

// NON_MATCHING: codegen only: clang assigns a different set of callee-saved registers, orders the
// branches of the display-state test differently and resolves the message-id table to a local
// symbol instead of the original's anonymous global.
void MainScreenMsgPart::displayQueuedMessage() {
    if (mMessageQueue.size() < 1)
        return;

    auto* msg = mMessageQueue.front();
    if (!msg)
        return;

    if (mDisplayState != 2) {
        mMessageType = msg->mType;
        mText.copy(msg->mText);
        mMessageFlag = msg->mFlag;

        if (static_cast<u32>(mMessageType - 8) < 3u) {
            ksys::gdt::setFlag_UiInfoString(msg->mText, false);
            mDisplayState = 1;
        } else {
            mDisplayState = 2;
        }

        resetDurationTimer(&mTimer);
    }

    if (mDisplayState == 1) {
        eui::MessageString message(sead::SafeStringBase<char16>::cEmptyString.calcLength(),
                                   sead::SafeStringBase<char16>::cEmptyString.cstr());
        setWidgetString_0(mLayout, "T_Text_00", message);
    } else if (mDisplayState == 2) {
        eui::MessageString message;
        getMessage("LayoutMsg/MainScreen_00", sMessageIds[mMessageType], message);
        setWidgetString_0(mLayout, "T_Text_00", message);

        mMessageQueue.erase(msg);
        mDisplayState = 0;
    }

    if (auto* screen = sead::DynamicCast<ScreenEx>(eui::ScreenMgr::instance()->getScreen(0x25)))
        screen->requestCapture_();
}

// NON_MATCHING: codegen only: clang emits the front message's normalised type before the
// display-state check and lays out the clear-message fast path differently, so the block order and
// the function size differ slightly; every branch does the same work as the original.
void MainScreenMsgPart::queueInfoString(s32 type, const sead::SafeString& text) {
    const auto lock = sead::makeScopedLock(mQueueMutex);

    bool same_as_front = false;
    bool clearsQueue = false;
    if (mMessageQueue.size() >= 1) {
        auto* msg = mMessageQueue.front();
        if (msg) {
            if (type == 0x2e) {
                mMessageQueue.clear();
                clearsQueue = true;
            } else if (msg->mType == 0x2e) {
                return;
            } else {
                same_as_front = isSameMessageType(msg->mType, type);
            }
        }
    }

    // A clear message only empties the queue; it skips the duplicate and persistence checks.
    if (!clearsQueue) {
        bool same_as_current = false;
        const u32 rel_state = static_cast<u32>(mState - 1);
        if (mState == 7 || (rel_state <= 4u && (rel_state & 1u) == 0))
            same_as_current = isSameMessageType(mMessageType, type);

        if (!same_as_front)
            mMessageQueue.clear();

        if (isPersistentMessageType(type)) {
            if (same_as_current && mText == text)
                return;

            if (same_as_front) {
                for (const auto& queued : mMessageQueue) {
                    if (queued.mText == text)
                        return;
                }
            }
        } else if (same_as_front) {
            return;
        }
    }

    if (mMessageQueue.isFull()) {
        if (auto* msg = mMessageQueue.front())
            mMessageQueue.erase(msg);
    }

    if (mMessageQueue.isFull())
        return;

    auto* msg = mMessageQueue.emplaceBack();
    if (!msg)
        return;

    msg->mType = type;
    msg->mText.copy(text);
    msg->mFlag = 0;
}

void MainScreenMsgPart::pushMessage(s32 type) {
    const auto lock = sead::makeScopedLock(mQueueMutex);

    mMessageQueue.clear();
    if (mMessageQueue.isFull())
        return;

    auto* msg = mMessageQueue.emplaceBack();
    if (!msg)
        return;

    msg->mType = type;
    msg->mText.copy(sead::SafeStringBase<char>::cEmptyString);
    msg->mFlag = 1;
}

void MainScreenMsgPart::onScreenUnload() {
    const u32 rel_state = static_cast<u32>(mState - 1);
    if (mState != 7 && !(rel_state <= 4u && (rel_state & 1u) == 0))
        return;

    mMessageQueue.clear();
    mDisplayState = 0;
    mMessageType = -1;
    mText.clear();
    mMessageFlag = 0;
    resetDurationTimer(&mTimer);
    Control::requestClose(false);
}

void MainScreenMsgPart::onMenuClosed() {
    if (!isEquipChangedFlagSet(0))
        return;

    if ((mMessageType | 1) != 9)
        return;

    mMessageQueue.clear();
    mDisplayState = 0;
    mMessageType = -1;
    mText.clear();
    mMessageFlag = 0;
    resetDurationTimer(&mTimer);
    Control::requestClose(false);
}

}  // namespace uking::ui
