#include "Game/Actor/Action/actionFireWood.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Event/eventDemoCall.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace uking::action {

// Message handled when the burning actor is hit; it triggers the Demo007_1 event.
static constexpr u32 cTriggerDemoMessageType = 0x0180001c;

FireWood::FireWood(const InitArg& arg) : FireBurnBase(arg) {}

FireWood::~FireWood() = default;

bool FireWood::init_(sead::Heap* heap) {
    return FireBurnBase::init_(heap);
}

void FireWood::enter_(ksys::act::ai::InlineParamPack* params) {
    FireBurnBase::enter_(params);

    mIsDemoTriggered = false;
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 0;

    auto* actor = mActor;
    auto* main_body = actor->getMainBody();
    auto* barrier = actor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), "Barrier");

    auto* physics = mActor->getPhysics();
    auto* handler = ksys::phys::System::instance()->getSystemGroupHandler(
        ksys::phys::ContactLayerType::Entity, 1);
    if (physics)
        physics->assignSystemGroupHandler(handler);

    if (main_body && actor->getMapObject())
        main_body->changeMotionType(ksys::phys::MotionType::Fixed);

    if (barrier) {
        barrier->setContactAll();
        barrier->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }
}

void FireWood::leave_() {
    FireBurnBase::leave_();
}

void FireWood::loadParams_() {
    FireBurnBase::loadParams_();
    mActor->getRootAi()->getAITreeVariable2(&mIsDrop_a, sead::SafeString("IsDrop"));
}

void FireWood::calc_() {
    FireBurnBase::calc_();

    if (!mIsDemoTriggered)
        return;

    auto* manager = ksys::evt::Manager::instance();
    if (!manager || manager->getActiveContext() || (manager->getFlags() & 0x100))
        return;

    mIsDemoTriggered = false;
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 0;
}

void FireWood::setBurning(bool burning) {
    mIsBurning = burning;

    if (burning) {
        ksys::act::enableAttClient(mActor, sead::SafeString("KillTime"));
        mActor->emitBasicSigOn();
        if (*mIsDrop_a) {
            auto* body = mActor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), "Cutting");
            if (body)
                body->addToWorld();
        }
    } else {
        ksys::act::disableAttClient(mActor, sead::SafeString("KillTime"));
        mActor->emitBasicSigOff();
        if (*mIsDrop_a) {
            auto* body = mActor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), "Cutting");
            if (body)
                body->removeFromWorld();
        }
    }
}

bool FireWood::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cTriggerDemoMessageType)
        return FireBurnBase::handleMessage_(message);

    if (!mIsBurning || !canTriggerDemo())
        return FireBurnBase::handleMessage_(message);

    if (!uking::event::callDemo007_1(mActor))
        return false;

    mIsDemoTriggered = true;
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 1;
    return true;
}

// NON_MATCHING: identical logic and calls; the optimizer tail-merges the duplicated "return
// false" blocks into a single one (the original keeps a separate copy for the early delete checks
// and for the life/counter checks), which also flips one equivalent comparison (greater than zero
// vs greater or equal to one). Code layout only.
bool FireWood::canTriggerDemo() {
    if (mActor->isDelete())
        return false;

    if (mActor->isDeleteRequested())
        return false;

    const ksys::act::ActorParam* actor_param = mActor->getParam();
    if (!actor_param)
        return true;

    const ksys::res::DamageParam* damage_param = actor_param->getRes().mDamageParam;
    if (!damage_param)
        return true;

    if (!damage_param->mBreakable.ref())
        return true;

    auto* life = mActor->getLife();
    if (life && *life < 1)
        return false;

    if (auto* damage_mgr = sead::DynamicCast<uking::act::DamageMgr>(mActor->getDamageMgr())) {
        if (damage_mgr->isCounterState())
            return false;

        if (static_cast<s32>(damage_mgr->getDamage()) > 0)
            return false;
    }

    return true;
}

}  // namespace uking::action
