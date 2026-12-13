#include "Game/Actor/Action/actionForkGanonBeastHeadBarrier.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/seadGeometry.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

ForkGanonBeastHeadBarrier::ForkGanonBeastHeadBarrier(const InitArg& arg)
    : ksys::act::ai::Action(arg), mSender(*getActor()) {}

ForkGanonBeastHeadBarrier::~ForkGanonBeastHeadBarrier() = default;

bool ForkGanonBeastHeadBarrier::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkGanonBeastHeadBarrier::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkGanonBeastHeadBarrier::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkGanonBeastHeadBarrier::loadParams_() {
    getStaticParam(&mBarrierRad_s, "BarrierRad");
    getStaticParam(&mBarrierFront_s, "BarrierFront");
    getStaticParam(&mBarrierBack_s, "BarrierBack");
    getStaticParam(&mBarrierHeight_s, "BarrierHeight");
    getStaticParam(&mBarrierHeightMax_s, "BarrierHeightMax");
}

void ForkGanonBeastHeadBarrier::calc_() {
    if (!isPlayerInBarrier())
        return;

    auto* actor = getActor();
    const sead::Vector3f pos = actor->getMtx().getTranslation();

    mSender.mPayload.lock.lock();
    mSender.mPayload.link.acquire(actor, false);
    mSender.mPayload.pos = pos;
    mSender.mPayload.lock.unlock();

    mSender.sendMessageToProcLink(&uking::act::PlayerInfo::getSomeProcLink(), false);

    eft::Effect effect;
    ksys::xlink::xlinkSearchAndEmit(getActor(), "Shockwave", ksys::xlink::SearchType::Both,
                                    &effect);
    effect.setPosition(uking::act::getPlayerPosition());
}

// NON_MATCHING: the compiler hoists the actor position loads and keeps the normalised direction
// in floating-point registers instead of reusing the integer registers that held the raw
// components, so the saved registers and the instruction order differ. The logic is identical.
bool ForkGanonBeastHeadBarrier::isPlayerInBarrier() {
    auto* actor = getActor();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
    if (uking::act::PlayerBase::isGroundForEvent(accessor))
        return false;

    const sead::Matrix34f& actor_mtx = actor->getMtx();
    const sead::Vector3f actor_pos = actor_mtx.getTranslation();
    sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();

    const f32 height = player_pos.y - actor_pos.y;
    if (height < *mBarrierHeight_s)
        return false;
    if (*mBarrierHeightMax_s < height)
        return false;

    player_pos.y = 0.0f;

    sead::Vector3f dir = actor_mtx.getBase(2);
    dir.y = 0.0f;
    dir.normalize();

    const sead::Vector3f back(actor_pos.x + dir.x * *mBarrierBack_s, 0.0f,
                              actor_pos.z + dir.z * *mBarrierBack_s);
    const sead::Vector3f front(actor_pos.x + dir.x * *mBarrierFront_s, 0.0f,
                               actor_pos.z + dir.z * *mBarrierFront_s);

    const sead::Segment<sead::Vector3f> segment(back, front);
    const f32 dist_sq =
        sead::Geometry::calcSquaredDistancePointToSegment(player_pos, segment, nullptr);
    return dist_sq <= *mBarrierRad_s * *mBarrierRad_s;
}

}  // namespace uking::action
