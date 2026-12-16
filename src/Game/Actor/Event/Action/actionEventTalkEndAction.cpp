#include "Game/Actor/Event/Action/actionEventTalkEndAction.h"

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

EventTalkEndAction::EventTalkEndAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventTalkEndAction::~EventTalkEndAction() = default;

bool EventTalkEndAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventTalkEndAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mCloseRequested = false;
}

void EventTalkEndAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventTalkEndAction::loadParams_() {}

void EventTalkEndAction::calc_() {
    auto* ui = ksys::ui::UI::instance();

    if (isFinished())
        return;
    if (isFailed())
        return;

    if (!ui->isMessageDialogOpen()) {
        setFinished();
        return;
    }

    if (mCloseRequested)
        return;

    mCloseRequested = true;
    ui->closeMessageDialog();
}

}  // namespace uking::action
