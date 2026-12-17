#include "Game/Actor/Action/actionXLinkEventFadeAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Handle.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace uking::action {

XLinkEventFadeAction::XLinkEventFadeAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

XLinkEventFadeAction::~XLinkEventFadeAction() = default;

bool XLinkEventFadeAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: register allocation differs (the compiler uses one more callee-saved register and
// a slightly different stack frame); the calls, their arguments and their order are identical.
bool XLinkEventFadeAction::oneShot_() {
    auto* effects = getActor()->getXLink();
    if (!effects)
        return false;

    if (!mELinkKey_d.isEmpty()) {
        if (auto* user = effects->mELinkUserInstance) {
            xlink2::Handle handle;
            if (user->searchEmittingEvent(&handle, mELinkKey_d.cstr())) {
                auto* event = handle.getEvent();
                if (event && event->getCreateId() == u32(handle.getCreateId())) {
                    auto* event_user = event->getUserInstance();
                    event_user->checkAndErrorCallInCalc(
                        "HandleELink::fade(%s)",
                        xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                    event_user->printLogFadeOrKill(
                        event, "HandleELink::fade(%s)",
                        xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                    event->fade(-1);
                }
            }
        }
    }

    if (!mSLinkKey_d.isEmpty()) {
        if (auto* user = effects->mSLinkUserInstance) {
            xlink2::Handle handle;
            if (user->searchEmittingEvent(&handle, mSLinkKey_d.cstr())) {
                auto* event = handle.getEvent();
                if (event && event->getCreateId() == u32(handle.getCreateId())) {
                    auto* event_user = event->getUserInstance();
                    event_user->checkAndErrorCallInCalc(
                        "HandleSLink::fade(%s)",
                        xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                    event_user->printLogFadeOrKill(
                        event, "HandleSLink::fade(%s)",
                        xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                    event->fade(-1);
                }
            }
        }

        if (ksys::evt::Manager::instance()->getActiveEvent()) {
            if (auto* info = ksys::evt::Manager::instance()->getActiveEventXlinkInfo()) {
                auto* event_effects = info->getXLink();
                if (event_effects && event_effects->mSLinkUserInstance) {
                    auto* user = event_effects->mSLinkUserInstance;
                    xlink2::Handle handle;
                    if (user->searchEmittingEvent(&handle, mSLinkKey_d.cstr())) {
                        auto* event = handle.getEvent();
                        if (event && event->getCreateId() == u32(handle.getCreateId())) {
                            auto* event_user = event->getUserInstance();
                            event_user->checkAndErrorCallInCalc(
                                "HandleSLink::fade(%s)",
                                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                            event_user->printLogFadeOrKill(
                                event, "HandleSLink::fade(%s)",
                                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                            event->fade(-1);
                        }
                    }
                }
            }
        }
    }

    return true;
}

void XLinkEventFadeAction::loadParams_() {
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

}  // namespace uking::action
