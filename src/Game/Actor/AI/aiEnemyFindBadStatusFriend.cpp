#include "Game/Actor/AI/aiEnemyFindBadStatusFriend.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

EnemyFindBadStatusFriend::EnemyFindBadStatusFriend(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyFindBadStatusFriend::~EnemyFindBadStatusFriend() = default;

bool EnemyFindBadStatusFriend::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyFindBadStatusFriend::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool EnemyFindBadStatusFriend::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyFindBadStatusFriend::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyFindBadStatusFriend::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToStasisChild();
}

// NON_MATCHING: pure codegen difference. The temporary position vector and the actor accessor are
// placed in different stack slots and two of the vector components are stored together by a wider
// store instead of one at a time. The position that is passed to the child and the child that is
// entered are the same.
void EnemyFindBadStatusFriend::changeToStasisChild() {
    ksys::act::ai::InlineParamPack pack;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    pack.addVec3(accessor.getActorMtx().getTranslation(), "TargetPos", -1);
    changeChild("ビタロック", &pack);
}

// NON_MATCHING: pure codegen difference. The components of the actor position are loaded and
// written to the temporary vector in a different order; the original writes them one at a time
// while here two of them are merged into a wider store, and the parameter key is prepared in
// between. The values that are passed to the child and all side effects are identical.
void EnemyFindBadStatusFriend::calc_() {
    auto* child = getCurrentChild();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    // Fail when the target can no longer be kept frozen.
    if (child->isChangeable() && !accessor.isStopFromStopTimer())
        setFailed();

    child->setDynamicParam(accessor.getActorMtx().getTranslation(), "TargetPos");
}

void EnemyFindBadStatusFriend::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyFindBadStatusFriend::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
