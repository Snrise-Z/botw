#include "Game/Actor/Action/actionEventSetAttentionForbidSale.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

EventSetAttentionForbidSale::EventSetAttentionForbidSale(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventSetAttentionForbidSale::~EventSetAttentionForbidSale() = default;

bool EventSetAttentionForbidSale::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSetAttentionForbidSale::loadParams_() {}

// NON_MATCHING: identical logic, call sequence and size; the compiler schedules the accessor
// zero-initialisation and the message tag register differently and uses a different stack slot for
// the message-type temporary.
bool EventSetAttentionForbidSale::oneShot_() {
    auto* proc_link = ksys::evt::Manager::instance()->getActiveEventActorLink();
    if (!proc_link || !proc_link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(proc_link, &accessor);

    if (accessor.hasProc() && accessor.hasTag(ksys::act::tags::Mannequin)) {
        const s32 state = ksys::act::getPlacedItemCountState(mActor, &accessor, nullptr);
        ksys::gdt::setFlag_PlacedItemCountState(state, false);
        ksys::act::updateGroupingDisplayItem(mActor, &accessor, false, nullptr, nullptr);
    } else {
        const s32 count = ksys::gdt::getFlag_Shop_TradeItemNum(false);
        u32 mask[8] = {};
        s32 state = 4;
        for (s32 i = 0; i < count; ++i) {
            const s32 new_state = ksys::act::getPlacedItemCountState(mActor, &accessor, mask);
            ksys::act::ActorLinkConstDataAccess out;
            if (state == 0 || state == 2) {
                if (new_state == 1)
                    state = new_state;
            } else if (state == 4) {
                state = new_state;
            }

            const bool has_tag = ksys::act::hasTag(mActor, ksys::act::tags::GroupingDisplayItem);
            ksys::act::updateGroupingDisplayItem(mActor, &accessor, has_tag, &out, mask);

            sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x300000e),
                             nullptr);
            accessor.acquireActor(out);
        }
        ksys::gdt::setFlag_PlacedItemCountState(state, false);
    }

    return false;
}

}  // namespace uking::action
