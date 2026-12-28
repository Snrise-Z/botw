#include "Game/Actor/Action/actionWarpToPos.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WarpToPos::WarpToPos(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpToPos::~WarpToPos() = default;

bool WarpToPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WarpToPos::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

bool WarpToPos::oneShot_() {
    if (!mActor)
        return false;

    mScale.set(mActor->getScale());
    updateWarpMtx();

    auto* actor = mActor;
    actor->setMtx(mWarpMtx, true, true);
    actor->onMtxUpdated();
    return true;
}

}  // namespace uking::action
