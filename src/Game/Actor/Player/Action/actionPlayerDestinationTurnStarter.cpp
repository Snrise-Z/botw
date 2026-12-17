#include "Game/Actor/Player/Action/actionPlayerDestinationTurnStarter.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

PlayerDestinationTurnStarter::PlayerDestinationTurnStarter(const InitArg& arg) : PlayerAction(arg) {
    mProcLink.reset();
}

PlayerDestinationTurnStarter::~PlayerDestinationTurnStarter() = default;

bool PlayerDestinationTurnStarter::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerDestinationTurnStarter::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    updateAnimation();

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    mProcLink.reset();
    mProcLink = *ksys::act::getBaseProcLinkForActorOrDummy(mActor);
    if (!mProcLink.hasProc())
        return;

    f32 x;
    f32 z;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mProcLink, &accessor);
        const sead::Matrix34f& mtx = accessor.getActorMtx();
        x = mtx.m[0][3];
        z = mtx.m[2][3];
    }

    mDestinationYaw =
        sead::Mathf::atan2Idx(x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x,
                              z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z);

    if (static_cast<uking::act::Player*>(mActor)->isRidingHorse())
        setFinished();
}

void PlayerDestinationTurnStarter::updateAnimation() {
    const sead::SafeString& current_as = mActor->getASList()->getCurrentASName(0, 0);
    if (current_as != "DemoWait") {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                            -1.0f);
    }
}

void PlayerDestinationTurnStarter::calc_() {
    if (static_cast<uking::act::Player*>(mActor)->setYawMtx(&mDestinationYaw, -1.0f, -1, -1)) {
        if (isAnimFinished())
            setFinished();
    }

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

void PlayerDestinationTurnStarter::leave_() {}

void PlayerDestinationTurnStarter::loadParams_() {}

bool PlayerDestinationTurnStarter::isAnimFinished() const {
    return true;
}

bool PlayerDestinationTurnStarter::usesPartBind() const {
    return true;
}

}  // namespace uking::action
