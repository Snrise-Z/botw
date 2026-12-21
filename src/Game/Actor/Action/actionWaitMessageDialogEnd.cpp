#include "Game/Actor/Action/actionWaitMessageDialogEnd.h"

#include "KingSystem/System/UI/UI.h"

namespace uking::action {

WaitMessageDialogEnd::WaitMessageDialogEnd(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitMessageDialogEnd::~WaitMessageDialogEnd() = default;

bool WaitMessageDialogEnd::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitMessageDialogEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaitMessageDialogEnd::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitMessageDialogEnd::loadParams_() {}

void WaitMessageDialogEnd::calc_() {
    auto* ui = ksys::ui::UI::instance();
    if (!ui)
        return;

    if (!ui->isMessageDialogOpen())
        return;
    if (!ui->isMessageDialogWaitingForInput())
        return;

    setFinished();
}

}  // namespace uking::action
