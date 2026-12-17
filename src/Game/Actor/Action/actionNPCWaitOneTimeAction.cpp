#include "Game/Actor/Action/actionNPCWaitOneTimeAction.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

NPCWaitOneTimeAction::NPCWaitOneTimeAction(const InitArg& arg) : NPCWait(arg) {}

NPCWaitOneTimeAction::~NPCWaitOneTimeAction() = default;

void NPCWaitOneTimeAction::calc_() {
    NPCWait::calc_();
    if (getActor()->getASList()->isSequenceFinished(0, 0))
        setFinished();
}

}  // namespace uking::action
