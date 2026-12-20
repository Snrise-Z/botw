#include "Game/Actor/Action/actionUnarmedLargeAttack.h"

namespace uking::action {

UnarmedLargeAttack::UnarmedLargeAttack(const InitArg& arg) : UnarmedAttack(arg) {}

UnarmedLargeAttack::~UnarmedLargeAttack() = default;

u32 UnarmedLargeAttack::getAttackType() {
    return 0x4002;
}

}  // namespace uking::action
