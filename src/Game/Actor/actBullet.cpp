#include "Game/Actor/actBullet.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

static constexpr u16 cHeldFlag = 1 << 7;

void Bullet::setAttackerMaybe(ksys::act::Actor* actor) {
    mAttackerLink.acquire(actor, false);
}

void Bullet::setOwner(ksys::act::Actor* actor) {
    mOwnerLink.acquire(actor, false);
}

bool Bullet::isHoldByOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                           const ksys::act::ActorLinkConstDataAccess& owner) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    accessor.debugLog(0, "isHoldByOwner");
    return (bullet->mFlags & cHeldFlag) && owner.hasProc(bullet->mOwnerLink);
}

bool Bullet::isHold(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    accessor.debugLog(0, "isHold");
    return (bullet->mFlags & cHeldFlag) != 0;
}

}  // namespace uking::act
