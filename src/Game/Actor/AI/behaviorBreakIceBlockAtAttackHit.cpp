#include "Game/Actor/AI/behaviorBreakIceBlockAtAttackHit.h"

#include "Game/Actor/System/actActorAtk.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::behavior {

BreakIceBlockAtAttackHit::BreakIceBlockAtAttackHit(const InitArg& arg) : Behavior(arg) {}

BreakIceBlockAtAttackHit::~BreakIceBlockAtAttackHit() = default;

bool BreakIceBlockAtAttackHit::init_(sead::Heap*) {
    return true;
}

void BreakIceBlockAtAttackHit::enter() {}

// NON_MATCHING: Only the stack slot of the MessageType temporary passed by reference differs.
void BreakIceBlockAtAttackHit::calc() {
    if (!act::hasAttackInfo(mActor))
        return;

    const s32 count = act::getNumAttackInfo(mActor);
    for (s32 i = 0; i < count; ++i) {
        auto* hit = act::getAttackInfo(mActor, i);
        if (!hit || !ksys::act::hasTag(&hit->mProcLink, ksys::act::tags::IsIceMakerBlock))
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&hit->mProcLink, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                                 nullptr, true);
    }
}

void BreakIceBlockAtAttackHit::leave() {}

void BreakIceBlockAtAttackHit::loadParams() {}

}  // namespace uking::behavior
