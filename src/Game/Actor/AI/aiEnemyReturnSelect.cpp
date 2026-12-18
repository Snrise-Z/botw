#include "Game/Actor/AI/aiEnemyReturnSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyReturnSelect::EnemyReturnSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyReturnSelect::~EnemyReturnSelect() = default;

bool EnemyReturnSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool EnemyReturnSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool EnemyReturnSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler branches on the opposite outcome of
// canReturnAlongPlacementRail and jumps unconditionally to the other child name; the two child
// name blocks hold the same two instructions in both versions.
void EnemyReturnSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mCentralPos_d, "CentralPos", -1);

    if (hasPlacementRails(getActor())) {
        if (isRootAiParamINot5() || uking::act::canReturnAlongPlacementRail(getActor(), 2.0f))
            changeChild("帰還", &pack);
        else
            changeChild("未帰還", &pack);
    } else {
        sead::Vector3f home_pos;
        getActor()->getHomePos(&home_pos);
        if ((home_pos - *mCentralPos_d).length() > *mNotReturnDist_s)
            changeChild("未帰還", &pack);
        else
            changeChild("帰還", &pack);
    }
}

void EnemyReturnSelect::calc_() {}

void EnemyReturnSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyReturnSelect::loadParams_() {
    getStaticParam(&mNotReturnDist_s, "NotReturnDist");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

}  // namespace uking::ai
