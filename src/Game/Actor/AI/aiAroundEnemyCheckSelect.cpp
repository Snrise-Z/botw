#include "Game/Actor/AI/aiAroundEnemyCheckSelect.h"

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AroundEnemyCheckSelect::AroundEnemyCheckSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AroundEnemyCheckSelect::~AroundEnemyCheckSelect() = default;

// NON_MATCHING: pure codegen difference. The compiler accumulates the search result in a
// register and runs the awareness filter's destructor at a single point, while the original
// duplicates the destructor along the two outgoing paths; the search and the child selection are
// identical.
void AroundEnemyCheckSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::AwarenessInstance* awareness = mActor->getAwareness();
    if (!awareness) {
        changeChild("いない", params);
        return;
    }

    bool found = false;
    {
        IsEnemyOrAwarenessSearchTargetFilter filter;
        while (ksys::act::AwarenessSource* source =
                   awareness->getSourcePool().getNextSource(&filter)) {
            if (source->getDistance() < *mCheckDist_s) {
                found = true;
                break;
            }
        }
    }

    if (found)
        changeChild("いる", params);
    else
        changeChild("いない", params);
}

void AroundEnemyCheckSelect::calc_() {
    if (getCurrentChild()->isFinished()) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isFailed())
        setFailed();
}

void AroundEnemyCheckSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AroundEnemyCheckSelect::loadParams_() {
    getStaticParam(&mCheckDist_s, "CheckDist");
}

bool AroundEnemyCheckSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AroundEnemyCheckSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
