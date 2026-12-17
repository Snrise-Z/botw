#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"

namespace ksys::act {

RopeBase::~RopeBase() = default;

void RopeBase::actorHpStuff() {
    Actor::actorHpStuff();
}

void RopeBase::preDelete2_(const BaseProc::PreDeleteArg& arg) {
    destroyPhysicsConstraints(arg.do_not_destruct_immediately);
}

}  // namespace ksys::act
