#include "Game/Actor/Action/actionMamonoShopStand.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"

namespace uking::action {

MamonoShopStand::MamonoShopStand(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MamonoShopStand::~MamonoShopStand() = default;

bool MamonoShopStand::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MamonoShopStand::enter_(ksys::act::ai::InlineParamPack*) {
    if (mActor->isCalc())
        return;

    const auto* schedule = mActor->getSchedule();
    if (schedule && schedule->mTimelineName == "Action1") {
        const f32 distance = mActor->isCalc() ? 30.0f : 5.0f;
        const auto pos = mActor->getMtx().getTranslation();
        const auto& player_pos = act::getPlayerPosition();
        if (!(sead::Vector2f(pos.x - player_pos.x, pos.z - player_pos.z).length() < distance))
            return;
    }

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    if (auto* set = mActor->getRigidBodyByName("Body")) {
        const auto& bodies = set->getRigidBodies();
        for (s32 i = 0; i < bodies.size(); ++i) {
            if (auto* body = bodies[i])
                body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);
        }
    }
}

void MamonoShopStand::leave_() {
    ksys::act::ai::Action::leave_();
}

void MamonoShopStand::loadParams_() {}

void MamonoShopStand::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
