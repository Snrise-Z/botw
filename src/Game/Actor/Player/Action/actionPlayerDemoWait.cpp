#include "Game/Actor/Player/Action/actionPlayerDemoWait.h"

#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDemoWait::PlayerDemoWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDemoWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool swimming = static_cast<uking::act::Player*>(mActor)->isSwimming();

    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x1;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x200;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags4 |= 0x40;
    if (swimming)
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x400;

    if (static_cast<uking::act::Player*>(mActor)->isRidingMotorcycle()) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("MotorcycleWait", true,
                                                                            -1.0f);
    } else if (static_cast<uking::act::Player*>(mActor)->isRidingHorse()) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("HorseWait", true,
                                                                            -1.0f);
    } else if (static_cast<uking::act::Player*>(mActor)->isSwimming()) {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SwimWait", false,
                                                                            -1.0f);
    } else {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", false,
                                                                            -1.0f);
    }

    setFinished();
}

void PlayerDemoWait::leave_() {}

void PlayerDemoWait::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    const bool surfing = static_cast<uking::act::Player*>(mActor)->isSurfingOnGround();

    const sead::SafeString& current_as =
        static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0);
    if (surfing) {
        if (current_as == "Fall") {
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Land", true,
                                                                                -1.0f);
        } else if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
                   "Land") {
            if (static_cast<uking::act::Player*>(mActor)->getASList()->isASFinished(0, 0))
                static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait",
                                                                                    true, -1.0f);
        }
    } else if (current_as == "DemoWait") {
        sead::Vector3f start = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
        start.y += 0.5f;
        sead::Vector3f end = static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos;
        end.y -= 0.5f;
        if (!static_cast<uking::act::Player*>(mActor)->rayCastSimple(start, end, nullptr, nullptr))
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Fall", true,
                                                                                -1.0f);
    }

    if (static_cast<uking::act::Player*>(mActor)->getASList()->getCurrentASName(0, 0) ==
        "SwimWait") {
        if (!static_cast<uking::act::Player*>(mActor)->isSwimming())
            static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                                -1.0f);
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerDemoWait::isChangeable() const {
    return false;
}

}  // namespace uking::action
