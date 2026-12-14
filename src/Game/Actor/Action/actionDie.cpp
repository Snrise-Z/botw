#include "Game/Actor/Action/actionDie.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::action {

Die::Die(const InitArg& arg) : BlownOff(arg) {}

Die::~Die() = default;

bool Die::init_(sead::Heap* heap) {
    return BlownOff::init_(heap);
}

void Die::enter_(ksys::act::ai::InlineParamPack* params) {
    BlownOff::enter_(params);
    act::disableAttClientsAndTgtBodyContact(getActor());
}

void Die::leave_() {
    act::restoreTgtBodyContactLayer(getActor());
    BlownOff::leave_();
}

void Die::loadParams_() {
    BlownOff::loadParams_();
}

bool Die::isChangeable() const {
    return false;
}

void Die::calc_() {
    BlownOff::calc_();
}

}  // namespace uking::action
