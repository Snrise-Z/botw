#include "Game/Actor/Action/actionDemoResetBoneCtrl.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBoneControl.h"

namespace uking::action {

DemoResetBoneCtrl::DemoResetBoneCtrl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoResetBoneCtrl::~DemoResetBoneCtrl() = default;

bool DemoResetBoneCtrl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoResetBoneCtrl::loadParams_() {
    getDynamicParam(&mResetTarget_d, "ResetTarget");
}

bool DemoResetBoneCtrl::oneShot_() {
    auto* bone_control = ksys::act::getBoneControlImpl(getActor());
    if (!bone_control)
        return false;

    switch (*mResetTarget_d) {
    case 0:
        bone_control->reset();
        break;
    case 1:
        bone_control->getSpine().reset();
        break;
    case 2:
        bone_control->getEyeball().reset();
        break;
    }

    return true;
}

}  // namespace uking::action
