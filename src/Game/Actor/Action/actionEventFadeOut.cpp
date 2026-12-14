#include "Game/Actor/Action/actionEventFadeOut.h"

#include "KingSystem/Event/evtManager.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/uiScreenFadeDemo.h"
#include "KingSystem/ksys.h"

namespace uking::action {

EventFadeOut::EventFadeOut(const InitArg& arg) : EventFade(arg) {}

EventFadeOut::~EventFadeOut() = default;

bool EventFadeOut::init_(sead::Heap* heap) {
    return EventFade::init_(heap);
}

// NON_MATCHING: identical logic and instruction sequence; the original sets up an unused first
// argument before calling getFadeDemoScreen, which clang omits because the helper takes none.
void EventFadeOut::enter_(ksys::act::ai::InlineParamPack* params) {
    if (shouldSkipEventFadeOut()) {
        setFinished();
        mFlags.set(Flag::Changeable);
        return;
    }

    EventFade::enter_(params);

    auto* screen = getFadeDemoScreen();
    if (screen->isOpened() || screen->isOpening())
        return;

    screen->open(static_cast<eui::Screen::OpenOption>(1));
}

void EventFadeOut::leave_() {
    if (shouldSkipEventFadeOut())
        return;

    EventFade::leave_();
}

void EventFadeOut::loadParams_() {
    EventFade::loadParams_();
}

// NON_MATCHING: same codegen difference as enter_: an unused argument is set up before the
// getFadeDemoScreen call in the original.
void EventFadeOut::calc_() {
    if (isFinished() || isFailed())
        return;

    EventFade::calc_();

    auto* screen = getFadeDemoScreen();
    if (screen->isOpened()) {
        setFinished();
    } else {
        if (screen->isOpening())
            return;

        if (ksys::getSceneStatus() != 4) {
            sead::FixedSafeString<128> event_name;
            sead::FixedSafeString<128> flow_path;
            ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);

            sead::FixedSafeString<128> path;
            ksys::evt::getActiveEventFlowPath(mActor, &path);
        }

        setFailed();
    }

    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
