#include "Game/Actor/Action/actionAttackASController.h"

namespace uking::action {

// NON_MATCHING: DamageCallback's tail padding puts the controller's last byte at a different
// offset than the original's DamageCallback-derived member, which changes the zero-initialisation
// stores (and their scheduling) in this constructor only.
AttackASController::AttackASController(ksys::act::ai::ActionBase* owner) : ASController(owner) {}

void AttackASController::enter(ksys::act::ai::InlineParamPack* params) {}

void AttackASController::calc() {}

void AttackASController::leave() {}

void AttackASController::loadParams() {}

}  // namespace uking::action
