#include "Game/Actor/Action/actionAttackASController.h"

namespace uking::action {

// NON_MATCHING: the member zero-initialisation stores are ordered differently (instruction
// scheduling); every stored field is at the same offset as in the original.
AttackASController::AttackASController(ksys::act::ai::ActionBase* owner) : ASController(owner) {}

}  // namespace uking::action
