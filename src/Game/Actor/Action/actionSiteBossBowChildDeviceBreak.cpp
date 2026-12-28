#include "Game/Actor/Action/actionSiteBossBowChildDeviceBreak.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

SiteBossBowChildDeviceBreak::SiteBossBowChildDeviceBreak(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossBowChildDeviceBreak::~SiteBossBowChildDeviceBreak() = default;

bool SiteBossBowChildDeviceBreak::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossBowChildDeviceBreak::enter_(ksys::act::ai::InlineParamPack*) {
    mReactionTimer.reset(*mReactionTime_s);

    sead::Vector3f offset{0.0f, 2.0f, 0.0f};
    if (auto* damage = act::getDamageMgrDerived(mActor)) {
        damage->getDamageDir(&offset);
        offset.normalize();
        offset.y *= 1.1f;
    }

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    pos += offset;
    if (auto* body = mActor->getMainBody()) {
        body->changePosition(pos, ksys::phys::KeepAngularVelocity{false});
        body->setAngularVelocity({0.0f, 2.5f, 2.5f});
        body->setGravityFactor(1.0f);
    }
}

void SiteBossBowChildDeviceBreak::leave_() {
    ksys::act::ai::Action::leave_();
}

void SiteBossBowChildDeviceBreak::loadParams_() {
    getStaticParam(&mReactionTime_s, "ReactionTime");
    getStaticParam(&mIsDelete_s, "IsDelete");
}

void SiteBossBowChildDeviceBreak::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
