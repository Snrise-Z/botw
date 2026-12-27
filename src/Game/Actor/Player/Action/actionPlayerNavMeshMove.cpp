#include "Game/Actor/Player/Action/actionPlayerNavMeshMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

PlayerNavMeshMove::PlayerNavMeshMove(const InitArg& arg) : PlayerGuidedMove(arg) {}

void PlayerNavMeshMove::enter_(ksys::act::ai::InlineParamPack* params) {
    updateGuidedTargetPos();
    PlayerGuidedMove::enter_(params);
}

void PlayerNavMeshMove::leave_() {}

bool PlayerNavMeshMove::getTargetPos(sead::Vector3f* pos) {
    auto* actor = mActor;
    const auto start = actor->getMtx().getTranslation();
    auto* nav = actor->getNavMeshCharacter();
    if (!nav)
        return false;

    nav->mCS.lock();
    pos->set(nav->getSearchDirection());
    nav->mCS.unlock();
    const f32 distance = (nav->getSearchGoalPos() - start).length();
    if (pos->length() > distance) {
        const f32 length = pos->length();
        if (length > 0.0f)
            *pos *= distance / length;
    }
    *pos += actor->getMtx().getTranslation();
    return true;
}

bool PlayerNavMeshMove::isChangeable() const {
    return false;
}

void PlayerNavMeshMove::loadParams_() {
    PlayerGuidedMove::loadParams_();
}

void PlayerNavMeshMove::calc_() {
    PlayerGuidedMove::calc_();
}

}  // namespace uking::action
