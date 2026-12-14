#include "Game/Actor/Action/actionForceChangeAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::action {

ForceChangeAction::ForceChangeAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceChangeAction::~ForceChangeAction() = default;

// Walks the "/"-separated action tree path stored in the "Tree" static param, starting from the
// root AI's child, and requests a child change for every component.
// NON_MATCHING: the compiler lowers the loop continuation test to branches instead of a
// combined boolean and orders the iterator loads differently; the logic and calls are identical.
void ForceChangeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::FixedSafeString<64> name;
    auto* child = getActor()->getRootAi()->getChild(1);
    auto it = mTree_s.tokenBegin("/");
    auto end = mTree_s.tokenEnd("/");
    while (child && it != end) {
        it.getAndForward(&name);
        child = child->changeChildLater(name);
    }

    setFinished();
}

void ForceChangeAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForceChangeAction::loadParams_() {
    getStaticParam(&mTree_s, "Tree");
}

void ForceChangeAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
