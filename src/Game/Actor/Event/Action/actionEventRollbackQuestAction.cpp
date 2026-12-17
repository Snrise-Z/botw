#include "Game/Actor/Event/Action/actionEventRollbackQuestAction.h"

#include "KingSystem/Quest/qstManager.h"

namespace uking::action {

EventRollbackQuestAction::EventRollbackQuestAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventRollbackQuestAction::~EventRollbackQuestAction() = default;

bool EventRollbackQuestAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventRollbackQuestAction::loadParams_() {
    getDynamicParam(&mQuestName_d, "QuestName");
    getDynamicParam(&mStepName_d, "StepName");
}

// NON_MATCHING: identical logic, call sequence and size; the compiler emits the two argument
// addresses of rollbackQuestStep in the opposite order.
bool EventRollbackQuestAction::oneShot_() {
    auto* mgr = ksys::qst::Manager::instance();
    if (!mgr)
        return false;

    const auto& quest_name = mQuestName_d;
    const auto& step_name = mStepName_d;
    if (step_name.isEmpty())
        return false;

    mgr->rollbackQuestStep(quest_name, step_name, false);
    return true;
}

}  // namespace uking::action
