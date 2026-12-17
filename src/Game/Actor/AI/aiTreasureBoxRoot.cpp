#include "Game/Actor/AI/aiTreasureBoxRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/MagneComponent.h"
#include "Game/MagneMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// Message 0x03000007: received when the actor should stop being operated and go back to sleep.
static constexpr u32 cSleepMessageType = 0x03000007;

TreasureBoxRoot::TreasureBoxRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TreasureBoxRoot::~TreasureBoxRoot() = default;

bool TreasureBoxRoot::init_(sead::Heap* heap) {
    if (*mIsInGround_m)
        mIsOnGround = false;
    return true;
}

void TreasureBoxRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::Actor* actor = mActor;
    ksys::map::Object* map_object = actor->getMapObject();
    const bool check_link = actor->checkLinkBasicSig();
    const bool wait_revival = actor->isWaitRevivalForUsed();
    bool revival_flag = false;
    if (map_object)
        revival_flag = map_object->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalEnable);

    // The motion type itself is not used here; querying it keeps the body's state up to date.
    if (auto* body = actor->getMainBody())
        body->getMotionType();

    if (!*mIsInGround_m) {
        enter_init();
        return;
    }
    if (check_link | wait_revival | revival_flag) {
        enter_init();
        return;
    }
    if (!mIsOnGround) {
        changeToUndergroundChild();
        return;
    }
    enter_init();
}

void TreasureBoxRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler allocates the AI and the actor pointer to swapped callee-saved
// registers and stores the actor translation with a different store pattern; codegen only.
void TreasureBoxRoot::calc_() {
    ksys::act::Actor* actor = mActor;
    if (isCurrentChild("地中") && !mIsGroundMaterialApplied) {
        mIsGroundMaterialApplied = applyGroundMaterialToModelMaybe(actor, true, 1.0f, 1.0f);
        if (mIsGroundMaterialApplied)
            actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
    }

    auto* magne_component = actor->getMagneComponent();
    const bool not_grabbed = !magne_component || !magne_component->isMagneGrabbed();

    auto* magne_mgr = MagneMgr::instance();
    const bool magne_not_grabbing = magne_mgr && magne_mgr->isNotGrabbingOrFarMaybe();
    if ((not_grabbed || !magne_not_grabbing) && !mIsOnGround)
        return;

    if (!isCurrentChild("地中"))
        return;

    if (magne_mgr)
        magne_mgr->requestCancelMagneGrab();

    mIsOnGround = true;

    sead::Vector3f hit_pos = actor->getMtx().getTranslation();
    sead::Vector3f hit_normal = sead::Vector3f::zero;
    const bool hit = raycastGroundAlongUpAxis(&hit_pos, &hit_normal, true, *mInGroundOffsetY_s,
                                              *mInGroundScale_s);

    if (!mDigOutEffectPlayed) {
        eft::Effect effect{};
        ksys::xlink::xlinkSearchAndEmit(actor, "DigOut", ksys::xlink::SearchType::Both, &effect);
        effect.setPos(hit_pos);
        mDigOutEffectPlayed = true;
    }

    auto* body = actor->getMainBody();
    if (!body)
        return;

    if (!hit) {
        enter_init();
        return;
    }

    const sead::Vector3f jump_offset = sead::Vector3f::ey * *mJumpPower_s;
    const sead::Vector3f target = actor->getMtx().getTranslation() + jump_offset;
    body->changePosition(target, ksys::phys::KeepAngularVelocity{false}, sead::Mathf::epsilon());

    if (*mDebugDraw_s) {
        sead::Vector3f center_of_mass;
        body->getCenterOfMassInWorld(&center_of_mass);
    }
}

void TreasureBoxRoot::enter_init() {
    ksys::act::Actor* actor = mActor;
    ksys::phys::InstanceSet* physics = actor->getPhysics();
    if (physics) {
        if (*mIsInGround_m)
            physics->resetRigidBodyMotion();

        const sead::SafeString& name = actor->getName();
        if (name.findIndex("Iron") != -1 || name.findIndex("Wood") != -1 ||
            name.findIndex("Sandworm") != -1) {
            auto* cover_body = physics->findRigidBody("Cover");
            if (cover_body)
                cover_body->changeMotionType(ksys::phys::MotionType::Dynamic);
        }
    }

    mDigOutEffectPlayed = true;
    mIsOnGround = true;
    applyGroundMaterialToModelMaybe(actor, true, 0.0f, 1.0f);
    changeChild("地上");
}

void TreasureBoxRoot::changeToUndergroundChild() {
    ksys::act::Actor* actor = mActor;
    ksys::act::disableAllAttClients(actor);

    if (actor->getPhysics()) {
        auto* body_set = actor->getRigidBodyByName("Body");
        if (body_set) {
            auto& bodies = body_set->getRigidBodies();
            for (s32 i = 0, n = bodies.size(); i < n; ++i)
                bodies[i]->changeMotionType(ksys::phys::MotionType::Keyframed);
        }
    }

    mDigOutEffectPlayed = false;
    mIsOnGround = false;
    mIsGroundMaterialApplied = applyGroundMaterialToModelMaybe(actor, false, 1.0f, 1.0f);
    if (!mIsGroundMaterialApplied)
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    changeChild("地中");
}

// NON_MATCHING: the compiler schedules the two matrix products and the resulting stores in a
// different order and picks different temporary registers; codegen only.
bool TreasureBoxRoot::raycastGroundAlongUpAxis(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                               bool is_in_ground, f32 offset, f32 scale) {
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);

    const sead::Matrix34f& mtx = mActor->getMtx();

    sead::Vector3f start(0.0f, offset, 0.0f);
    start.mul(mtx);

    if (is_in_ground) {
        sead::Vector3f disp(0.0f, 1.0f, 0.0f);
        disp.rotate(mtx);
        query.setStartAndDisplacementScaled(start, disp, scale);
        query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::BackFace);
    } else {
        sead::Vector3f disp(0.0f, -1.0f, 0.0f);
        disp.rotate(mtx);
        query.setStartAndDisplacementScaled(start, disp, scale);
    }

    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    query.getHitPosition(hit_pos);
    query.getHitNormal(hit_normal);
    if (is_in_ground)
        hit_normal->negate();
    return true;
}

bool TreasureBoxRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cSleepMessageType)
        return false;

    ksys::act::Actor* actor = mActor;
    if (*mEnableRevival_m)
        actor->becomePreActor(1, ksys::act::BaseProc::DeleteReason::Normal);
    else
        actor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    return true;
}

void TreasureBoxRoot::loadParams_() {
    getStaticParam(&mInGroundOffsetY_s, "InGroundOffsetY");
    getStaticParam(&mInGroundScale_s, "InGroundScale");
    getStaticParam(&mOnGroundOffsetY_s, "OnGroundOffsetY");
    getStaticParam(&mOnGroundScale_s, "OnGroundScale");
    getStaticParam(&mJumpPower_s, "JumpPower");
    getStaticParam(&mDebugDraw_s, "DebugDraw");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

}  // namespace uking::ai
