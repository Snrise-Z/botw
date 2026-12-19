#include "Game/Actor/AI/aiAroundEnemyCheckSelect.h"

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AroundEnemyCheckSelect::AroundEnemyCheckSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AroundEnemyCheckSelect::~AroundEnemyCheckSelect() = default;

// NON_MATCHING: pure codegen difference. The compiler keeps the search result in a callee-saved
// register across the awareness filter's destructor and emits that destructor once before the
// child selection, while the original reuses the result register and duplicates the destructor on
// both branches; the search and the child selection are identical.
void AroundEnemyCheckSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::AwarenessSource* source = nullptr;

    if (mActor) {
        if (ksys::act::AwarenessInstance* awareness = mActor->getAwareness()) {
            IsEnemyOrAwarenessSearchTargetFilter filter;
            while ((source = awareness->getSourcePool().getNextSource(&filter)) != nullptr) {
                if (source->getDistance() < *mCheckDist_s)
                    break;
            }
        }
    }

    if (source)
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
