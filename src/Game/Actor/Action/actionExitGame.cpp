#include "Game/Actor/Action/actionExitGame.h"

#include <cstdlib>

#include "Game/E3Mgr.h"
#include "Game/Scene/StageBinder.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

ExitGame::ExitGame(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ExitGame::~ExitGame() = default;

bool ExitGame::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ExitGame::enter_(ksys::act::ai::InlineParamPack* params) {
    if (E3Mgr::instance() && E3Mgr::instance()->is2017Demo()) {
        quick_exit(0);
        return;
    }

    bool show_logo = true;
    if (*mShowLogo_d == 1) {
        show_logo = false;
    } else if (*mShowLogo_d != 0) {
        sead::FixedSafeString<128> event_name;
        sead::FixedSafeString<128> flow_path;
        ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
        sead::FixedSafeString<128> path;
        ksys::evt::getActiveEventFlowPath(mActor, &path);
    }

    createTitleStageBinder(0, show_logo);
}

void ExitGame::leave_() {
    ksys::act::ai::Action::leave_();
}

void ExitGame::loadParams_() {
    getDynamicParam(&mShowLogo_d, "ShowLogo");
}

void ExitGame::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
