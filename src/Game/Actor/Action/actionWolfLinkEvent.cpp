#include "Game/Actor/Action/actionWolfLinkEvent.h"

#include "Game/Actor/System/actWolfLinkMgr.h"

namespace uking::action {

WolfLinkEvent::WolfLinkEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WolfLinkEvent::~WolfLinkEvent() = default;

bool WolfLinkEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the switch is lowered to a comparison tree instead of a jump table; the control
// flow and the calls are identical.
void WolfLinkEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* mgr = WolfLinkMgr::instance();
    if (!mgr) {
        setFailed();
        return;
    }

    switch (*mAction_d) {
    case 1:
        if (!mgr->recreateWolfLinkAtCurrentPos(true))
            return;
        [[fallthrough]];
    case 0:
    case 2:
    case 3:
        setFinished();
        break;
    default:
        setFailed();
        break;
    }
}

void WolfLinkEvent::leave_() {
    ksys::act::ai::Action::leave_();
}

void WolfLinkEvent::loadParams_() {
    getDynamicParam(&mAction_d, "Action");
}

void WolfLinkEvent::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
