#include "Game/Actor/Action/actionKokkoCreateDrop.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/World/worldActorWorldInfo.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

KokkoCreateDrop::KokkoCreateDrop(const InitArg& arg) : CreateDropBase(arg) {}

KokkoCreateDrop::~KokkoCreateDrop() = default;

bool KokkoCreateDrop::init_(sead::Heap* heap) {
    return CreateDropBase::init_(heap);
}

void KokkoCreateDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    CreateDropBase::enter_(params);
}

void KokkoCreateDrop::leave_() {
    CreateDropBase::leave_();
}

void KokkoCreateDrop::loadParams_() {
    CreateDropBase::loadParams_();
}

bool KokkoCreateDrop::canCreateDrop() {
    if ((mActor->getWorldInfo()->getStateFlags().getDirect() & 0x6) != 0)
        return false;

    return !ksys::world::Manager::instance()->isPlayerIndoors();
}

void KokkoCreateDrop::calc_() {
    CreateDropBase::calc_();
}

}  // namespace uking::action
