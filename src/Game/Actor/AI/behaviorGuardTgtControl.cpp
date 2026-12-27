#include "Game/Actor/AI/behaviorGuardTgtControl.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::behavior {

GuardTgtControl::GuardTgtControl(const InitArg& arg) : Behavior(arg) {}

GuardTgtControl::~GuardTgtControl() = default;

void GuardTgtControl::enter() {
    mGuardActive = false;
    uking::act::setTgtRigidBodyQueryOnlyByName(mActor, mGuardTgtName.cstr());
}

void GuardTgtControl::leave() {
    uking::act::setTgtRigidBodyQueryOnlyByName(mActor, mGuardTgtName.cstr());
}

void GuardTgtControl::loadParams() {
    getString(&mGuardTgtName, "GuardTgtName");
}

}  // namespace uking::behavior
