#include "Game/Actor/Action/actionWarpPLToPosAndResetGimmick.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/Resetter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

WarpPLToPosAndResetGimmick::WarpPLToPosAndResetGimmick(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

WarpPLToPosAndResetGimmick::~WarpPLToPosAndResetGimmick() = default;

bool WarpPLToPosAndResetGimmick::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the reset type and reset option arguments are materialised with narrower moves than
// the original; the values are identical.
void WarpPLToPosAndResetGimmick::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);

    sead::Vector3f rotate(0.0f, *mRotationY_d, 0.0f);

    if (!Resetter::instance()->requestWarpResetToPos(0, *mSystemResetOption_d, *mDestination_d,
                                                     rotate, act::getActorScale(&accessor),
                                                     mAdditionalResetActor_d, false)) {
        sead::FixedSafeString<128> event_name;
        sead::FixedSafeString<128> flow_path;
        ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
        setFailed();
    }
}

void WarpPLToPosAndResetGimmick::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpPLToPosAndResetGimmick::loadParams_() {
    getDynamicParam(&mRotationY_d, "RotationY");
    getDynamicParam(&mDestination_d, "Destination");
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

void WarpPLToPosAndResetGimmick::calc_() {
    if (isFinished() || isFailed())
        return;

    if (Resetter::instance()->finishedReset())
        setFinished();
}

}  // namespace uking::action
