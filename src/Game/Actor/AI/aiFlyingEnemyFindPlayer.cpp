#include "Game/Actor/AI/aiFlyingEnemyFindPlayer.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

FlyingEnemyFindPlayer::FlyingEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

FlyingEnemyFindPlayer::~FlyingEnemyFindPlayer() = default;

bool FlyingEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void FlyingEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void FlyingEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

void FlyingEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
}

bool FlyingEnemyFindPlayer::isLineOfSightClear(const sead::Vector3f& target_pos) const {
    auto* actor = sead::DynamicCast<act::DynamicActor>(mActor);
    if (!actor)
        return false;

    auto* link = getEnemyTargetLink(actor);
    if (!link)
        return false;

    sead::Vector3f from;
    actor->getMtx().getTranslation(from);
    from.y += 0.1f;
    const auto to = target_pos;
    constexpr auto type = ksys::phys::ContactLayerType::Entity;
    auto* group = act::getActorPhysicsSystemGroupHandler(actor, type);
    ksys::phys::RayCastBodyQuery query(group, ksys::phys::GroundHit::HitAll);

    // Keep the target acquired until the ray cast has finished using its group.
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (auto* target_group = act::getSystemGroupHandlerFromProcLink(link, type))
        query.addIgnoredGroup(target_group);

    using ksys::phys::ContactLayer;
    query.enableLayer(ContactLayer::EntityGround);
    query.enableLayer(ContactLayer::EntityGroundRough);
    query.enableLayer(ContactLayer::EntityGroundObject);
    query.enableLayer(ContactLayer::EntityGroundSmooth);
    query.enableLayer(ContactLayer::EntityObject);
    query.enableLayer(ContactLayer::EntityTree);
    query.setStartAndEnd(from, to);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);
    return !query.worldRayCast(type);
}

}  // namespace uking::ai
