#include "Game/Actor/Action/actionUnarmedLargeAttack.h"

namespace uking::action {

// Defined here (rather than in actionUnarmedAttack.cpp) so that the compiler can inline it into
// UnarmedLargeAttack's destructor below; this is where the original emits the complete-object
// destructor (D1) symbol.
UnarmedAttack::~UnarmedAttack() = default;

UnarmedLargeAttack::UnarmedLargeAttack(const InitArg& arg) : UnarmedAttack(arg) {}

UnarmedLargeAttack::~UnarmedLargeAttack() = default;

u32 UnarmedLargeAttack::getAttackType() {
    return 0x4002;
}

}  // namespace uking::action
