#include "Game/Actor/Event/Action/actionEventResetQuestAction.h"

#include "KingSystem/Quest/qstManager.h"

namespace uking::action {

EventResetQuestAction::EventResetQuestAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventResetQuestAction::~EventResetQuestAction() = default;

bool EventResetQuestAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventResetQuestAction::loadParams_() {
    getDynamicParam(&mQuestName_d, "QuestName");
}

bool EventResetQuestAction::oneShot_() {
    auto* mgr = ksys::qst::Manager::instance();
    if (!mgr)
        return false;

    mgr->resetQuest(mQuestName_d);
    return true;
}

}  // namespace uking::action
