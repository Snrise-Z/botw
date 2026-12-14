#include "Game/Actor/Action/actionXLinkEventCreateAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2EventELink.h"
#include "xlink2/xlink2EventSLink.h"
#include "xlink2/xlink2HandleELink.h"
#include "xlink2/xlink2HandleSLink.h"
#include "xlink2/xlink2Locator.h"
#include "xlink2/xlink2UserInstanceELink.h"
#include "xlink2/xlink2UserInstanceSLink.h"

namespace uking::action {

XLinkEventCreateAction::XLinkEventCreateAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

XLinkEventCreateAction::~XLinkEventCreateAction() = default;

bool XLinkEventCreateAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the EventSLink bit updates and position copy are scheduled differently and the
// combined result is canonicalised with an extra boolean comparison; the fields written and the
// calls made are identical.
bool XLinkEventCreateAction::oneShot_() {
    if (auto* active_event = ksys::evt::Manager::instance()->getActiveEvent())
        active_event->getFrameCount();

    bool elink_created = true;
    if (!mELinkKey_d.isEmpty()) {
        elink_created = false;
        auto* effects = getActor()->getXLink();
        if (effects != nullptr && effects->mELinkUserInstance != nullptr) {
            xlink2::Locator locator;
            auto* elink_user = static_cast<xlink2::UserInstanceELink*>(effects->mELinkUserInstance);
            if (elink_user->searchAsset(&locator, mELinkKey_d.cstr())) {
                xlink2::HandleELink handle;
                elink_user->emit(locator, &handle);

                auto* event = handle.getEvent();
                if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
                    // The delay-emit parameter is private in the xlink2 header, so address its
                    // declared trailing target pointer through a view of its layout.
                    auto* delay_tail = reinterpret_cast<EventELinkDelayEmitTail*>(
                        reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
                    if (delay_tail->mTarget != nullptr)
                        delay_tail->mTarget->mFlags |= 0x10;
                    elink_created = true;
                }
            }
        }
    }

    bool slink_created = false;
    if (mSLinkKey_d.isEmpty()) {
        slink_created = true;
    } else if (*mIsTargetDemoSLinkUser_d) {
        // Use the SLink user of the event that is currently playing.
        if (ksys::evt::Manager::instance()->getActiveEvent()) {
            if (auto* info = ksys::evt::Manager::instance()->__auto8()) {
                auto* effects = info->getXLink();
                if (effects != nullptr && effects->mSLinkUserInstance != nullptr) {
                    xlink2::Locator locator;
                    auto* slink_user =
                        static_cast<xlink2::UserInstanceSLink*>(effects->mSLinkUserInstance);
                    if (slink_user->searchAsset(&locator, mSLinkKey_d.cstr())) {
                        auto handle = slink_user->emit(locator);

                        auto* event = static_cast<xlink2::EventSLink*>(handle.getEvent());
                        if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
                            // EventSLink's flag word and position are private in the xlink2 header.
                            auto* base = reinterpret_cast<u8*>(event) + sizeof(xlink2::Event);
                            auto* bits = reinterpret_cast<u16*>(base);
                            bits[0] |= 0x100;
                            *reinterpret_cast<sead::Vector3f*>(base + 0x24) =
                                getActor()->getMtx().getTranslation();
                            bits[1] |= 0x100;
                        }
                        slink_created = true;
                    }
                }
            }
        }
    } else {
        // Use the actor's own SLink user.
        auto* effects = getActor()->getXLink();
        if (effects != nullptr && effects->mSLinkUserInstance != nullptr) {
            xlink2::Locator locator;
            auto* slink_user = static_cast<xlink2::UserInstanceSLink*>(effects->mSLinkUserInstance);
            if (slink_user->searchAsset(&locator, mSLinkKey_d.cstr())) {
                xlink2::HandleSLink handle;
                slink_user->emit(locator, &handle);

                auto* event = handle.getEvent();
                if (event != nullptr && event->getCreateId() == u32(handle.getCreateId()))
                    slink_created = true;
            }
        }
    }

    return elink_created && slink_created;
}

void XLinkEventCreateAction::loadParams_() {
    getDynamicParam(&mIsTargetDemoSLinkUser_d, "IsTargetDemoSLinkUser");
    getDynamicParam(&mELinkKey_d, "ELinkKey");
    getDynamicParam(&mSLinkKey_d, "SLinkKey");
}

}  // namespace uking::action
