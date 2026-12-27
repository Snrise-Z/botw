#include "Game/Actor/Action/actionSoundTriggerFadeAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Sound/sndExpressionSoundCtrl.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Handle.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2UserInstanceSLink.h"
#include "xlink2/xlink2Util.h"

namespace uking::action {

SoundTriggerFadeAction::SoundTriggerFadeAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SoundTriggerFadeAction::~SoundTriggerFadeAction() = default;

bool SoundTriggerFadeAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SoundTriggerFadeAction::loadParams_() {
    getDynamicParam(&mSound_d, "Sound");
}

bool SoundTriggerFadeAction::oneShot_() {
    // Prefer the sound user of the event that is currently playing.
    ksys::evt::Manager* manager = ksys::evt::Manager::instance();
    if (auto* xlink_info = manager->getActiveEventXlinkInfo()) {
        auto* effects = xlink_info->getXLink();
        if (effects != nullptr && effects->mSLinkUserInstance != nullptr) {
            if (fadeSoundHandle(effects->mSLinkUserInstance))
                return true;
        }
    }

    // Otherwise fall back to the actor's own sound user.
    if (auto* actor = getActor()) {
        auto* effects = actor->getXLink();
        if (effects != nullptr && effects->mSLinkUserInstance != nullptr) {
            if (fadeSoundHandle(effects->mSLinkUserInstance))
                return true;
        }
    }

    // Finally fall back to the ExpressionSound user.
    if (auto* user = ksys::snd::ExpressionSoundCtrl::instance()->getUserInstanceSLink())
        return fadeSoundHandle(user);

    return false;
}

// NON_MATCHING: register allocation differs (the compiler uses one more callee-saved register and
// assigns a few values to different registers); the calls, their arguments and their order are
// identical.
bool SoundTriggerFadeAction::fadeSoundHandle(xlink2::UserInstance* user) {
    xlink2::Handle handle;
    if (!user->searchEmittingEvent(&handle, mSound_d.cstr()))
        return false;

    xlink2::Event* event = handle.getEvent();
    if (event != nullptr && event->getCreateId() == static_cast<u32>(handle.getCreateId())) {
        xlink2::UserInstance* event_user = event->getUserInstance();
        event_user->checkAndErrorCallInCalc(
            "HandleSLink::fade(%s)",
            xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
        event_user->printLogFadeOrKill(
            event, "HandleSLink::fade(%s)",
            xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
        event->fade(-1);
    }

    return true;
}

}  // namespace uking::action
