#include "Game/Actor/AI/aiGuardianWait.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

GuardianWait::GuardianWait(const InitArg& arg) : GuardianAI(arg) {}

GuardianWait::~GuardianWait() = default;

bool GuardianWait::init_(sead::Heap* heap) {
    return GuardianAI::init_(heap);
}

void GuardianWait::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianAI::enter_(params);

    if (ksys::map::findLinkedRail(getActor(), 0)) {
        changeChild("レール移動");
        return;
    }

    // Without a rail to follow, the guardian roams around its home position instead.
    sead::Vector3f home_pos;
    getActor()->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "CentralPos", -1);
    changeChild("ランダム移動", &pack);
}

void GuardianWait::calc_() {
    GuardianAI::calc_();
}

void GuardianWait::leave_() {
    GuardianAI::leave_();
}

void GuardianWait::loadParams_() {
    GuardianAI::loadParams_();
}

}  // namespace uking::ai
