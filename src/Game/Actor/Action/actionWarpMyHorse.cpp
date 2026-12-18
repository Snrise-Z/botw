#include "Game/Actor/Action/actionWarpMyHorse.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

WarpMyHorse::WarpMyHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpMyHorse::~WarpMyHorse() = default;

bool WarpMyHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the warp message type temporary is placed in a different stack slot; the rest is
// identical.
bool WarpMyHorse::oneShot_() {
    auto& horse_link = act::HorseMgr::instance()->getOwnedHorseLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&horse_link, &accessor);

    sead::Vector3f rotate(0.0f, sead::Mathf::deg2rad(*mDirection_d), 0.0f);
    sead::Vector3f translate(*mPositionX_d, *mPositionY_d, *mPositionZ_d);
    mMtx.makeSRT(sead::Vector3f::ones, rotate, translate);

    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x03800015),
                             &mMtx, true);
    return true;
}

void WarpMyHorse::loadParams_() {
    getDynamicParam(&mPositionX_d, "PositionX");
    getDynamicParam(&mPositionY_d, "PositionY");
    getDynamicParam(&mPositionZ_d, "PositionZ");
    getDynamicParam(&mDirection_d, "Direction");
}

}  // namespace uking::action
