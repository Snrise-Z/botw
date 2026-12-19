#include "Game/Actor/AI/aiEnemyConfuse.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyConfuse::EnemyConfuse(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyConfuse::~EnemyConfuse() = default;

bool EnemyConfuse::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyConfuse::enter_(ksys::act::ai::InlineParamPack* params) {
    mConfuseTimer = static_cast<f32>(*mConfuseTime_s);

    sead::Vector3f home_pos;
    getActor()->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "CentralPos", -1);
    changeChild("行動", &pack);
}

// NON_MATCHING: pure codegen difference. The original keeps the child's virtual table pointer
// loaded across the branch that tests whether the child has finished, while here it is reloaded
// before the second virtual call, which makes the function four bytes longer. The calls that are
// made and the flags that are set are the same.
void EnemyConfuse::calc_() {
    if (mConfuseTimer > 0.0f)
        ksys::Timer::update(&mConfuseTimer, -1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!child->isChangeable())
        return;

    if (mConfuseTimer <= 0.0f)
        setFinished();
}

void EnemyConfuse::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyConfuse::loadParams_() {
    getStaticParam(&mConfuseTime_s, "ConfuseTime");
}

}  // namespace uking::ai
