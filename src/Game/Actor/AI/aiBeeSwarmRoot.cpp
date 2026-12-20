#include "Game/Actor/AI/aiBeeSwarmRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/Damage/actSwarmDamageStatus.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actSwarm.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

BeeSwarmRoot::BeeSwarmRoot(const InitArg& arg) : SwarmRoot(arg) {}

// NON_MATCHING: the temporary MessageType is placed in a different stack slot than in the
// original, so the address passed to sendMessageMaybe is materialised differently; the calls,
// conditions and values are identical.
BeeSwarmRoot::~BeeSwarmRoot() {
    auto& link = mActor->getCreateArgBaseProcLink();
    if (link.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x0300000d),
                                 nullptr, false);
    }
}

bool BeeSwarmRoot::init_(sead::Heap* heap) {
    return SwarmRoot::init_(heap);
}

// NON_MATCHING: the original calls the element state getter without passing its state argument
// (every implementation ignores it), so our build also zeroes the unused argument; the calls,
// conditions and stored values are identical.
void BeeSwarmRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SwarmRoot::enter_(params);

    // Bit 3 of the attack attribute is the attribute of attacks that ignore guards.
    uking::act::getActorAttackSensor(mActor)->mAttackAttrMask |= 0x8;

    if (auto* swarm = sead::DynamicCast<uking::act::Swarm>(mActor)) {
        auto* status = static_cast<uking::act::DamageStatus*>(swarm->getElementState(0));
        if (auto* swarm_status = sead::DynamicCast<uking::act::SwarmDamageStatus>(status))
            swarm_status->mSpreadsStatusDamageToUnits.setBit(0);
    }
}

void BeeSwarmRoot::calc_() {
    SwarmRoot::calc_();
}

void BeeSwarmRoot::leave_() {
    SwarmRoot::leave_();
}

void BeeSwarmRoot::loadParams_() {
    SwarmRoot::loadParams_();
}

bool BeeSwarmRoot::shouldChangeToReaction() {
    return SwarmRoot::shouldChangeToReaction();
}

}  // namespace uking::ai
