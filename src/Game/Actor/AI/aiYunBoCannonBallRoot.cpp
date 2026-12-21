#include "Game/Actor/AI/aiYunBoCannonBallRoot.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

YunBoCannonBallRoot::YunBoCannonBallRoot(const InitArg& arg) : CannonBallRoot(arg) {}

YunBoCannonBallRoot::~YunBoCannonBallRoot() = default;

bool YunBoCannonBallRoot::init_(sead::Heap* heap) {
    return CannonBallRoot::init_(heap);
}

void YunBoCannonBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    CannonBallRoot::enter_(params);

    // The cannon plays a different XLink action depending on the cannon spot it was placed at.
    const s32 cannon_spot = *mCannonSpot_m;
    auto* actor = mActor;
    switch (cannon_spot) {
    case 0:
        actor->setXLinkActionName("CustomFireBridge", false, true);
        break;
    case 1:
        actor->setXLinkActionName("CustomFireBattle", false, true);
        break;
    default:
        break;
    }
}

void YunBoCannonBallRoot::calc_() {
    CannonBallRoot::calc_();
}

void YunBoCannonBallRoot::leave_() {
    CannonBallRoot::leave_();
}

void YunBoCannonBallRoot::loadParams_() {
    CannonBallRoot::loadParams_();
    getMapUnitParam(&mCannonSpot_m, "CannonSpot");
}

}  // namespace uking::ai
