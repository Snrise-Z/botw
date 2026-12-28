#include "Game/Actor/AI/behaviorAcceptLSwordDamageDCCallback.h"

namespace uking::behavior {

AcceptLSwordDamageDCCallback::AcceptLSwordDamageDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

AcceptLSwordDamageDCCallback::~AcceptLSwordDamageDCCallback() = default;

ksys::act::DamageCallback* AcceptLSwordDamageDCCallback::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
