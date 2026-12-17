#include "Game/Actor/actRideableBase.h"

namespace uking::act {

void RideableBase::ASController::requestASForce() {
    mASRequestFlags |= 0x20;
}

}  // namespace uking::act
