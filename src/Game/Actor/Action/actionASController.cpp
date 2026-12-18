#include "Game/Actor/Action/actionASController.h"

namespace uking::action {

bool ASController::isFailed() const {
    return mFlags.isOn(Flag::Failed);
}

bool ASController::isFinished() const {
    return mFlags.isOn(Flag::Finished);
}

bool ASController::isChangeable() const {
    return mFlags.isOn(Flag::Changeable);
}

bool ASController::init(sead::Heap* heap) {
    return true;
}

}  // namespace uking::action
