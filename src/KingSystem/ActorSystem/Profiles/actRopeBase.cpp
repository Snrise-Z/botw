#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"

namespace ksys::act {

RopeBase::~RopeBase() = default;

void RopeBase::actorHpStuff() {
    Actor::actorHpStuff();
}

void RopeBase::preDelete3_(const BaseProc::PreDeleteArg& arg) {
    sub_7100ECED04(arg.do_not_destruct_immediately);
}

}  // namespace ksys::act
