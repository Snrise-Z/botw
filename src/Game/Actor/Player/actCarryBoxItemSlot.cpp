#include "Game/Actor/Player/actCarryBoxItemSlot.h"

#include <basis/seadNew.h>
#include <cmath>
#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actCarriedItemSlots.h"
#include "Game/Actor/Player/actIPlayer.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/Reaction/actReactionSLinkEmitter.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking {

// NON_MATCHING: pure codegen difference. The stores that initialise the members are emitted in a
// different order, the pair of floats at 0x70 is written with two paired stores instead of one
// doubleword store, and the identity quaternion is built from immediates instead of being read
// from the constant pool. The same fields receive the same values.
CarryBoxItemSlot::CarryBoxItemSlot() = default;

CarryBoxItemSlot::~CarryBoxItemSlot() {
    if (mBodyContactPointInfo) {
        if (mBody)
            mBody->setContactPointInfo(nullptr);
        ksys::phys::ContactPointInfo::free(mBodyContactPointInfo);
        mBodyContactPointInfo = nullptr;
    }

    if (mBodyNode) {
        delete mBodyNode;
        mBodyNode = nullptr;
    }

    if (mBody) {
        delete mBody;
        mBody = nullptr;
    }
}

// NON_MATCHING: pure codegen difference. Initialising the SphereParam and the field assignments
// that follow it are scheduled differently, so the values are kept in a different set of registers;
// the same fields and values are set.
void CarryBoxItemSlot::init(CarriedItemSlots* slots, s32 index, bool is_menu,
                            ksys::phys::SystemGroupHandler* system_group_handler,
                            sead::Heap* heap) {
    mCarriedItemSlots = slots;

    ksys::phys::SphereParam param;
    param.name = is_menu ? "InCarryBoxForMenu" : "InCarryBoxForGame";
    param.mass = 10.0f;
    param.inertia.set(0.4f, 0.4f, 0.4f);
    param.linear_damping = 1.0f;
    param.angular_damping = 1.0f;
    param.contact_layer = ksys::phys::ContactLayer::EntitySmallObject;
    param.no_hit_ground = true;
    param.no_hit_water = true;
    param.system_group_handler = system_group_handler;
    param.radius = 0.1f;
    param.common.material = ksys::phys::Material::Grass;

    mBody = ksys::phys::SphereRigidBody::make(&param, heap);
    mBodyNode = new (heap, 8) sead::TListNode<ksys::phys::RigidBody*>(mBody);
    mBodyContactPointInfo =
        ksys::phys::ContactPointInfo::make(heap, 1, sead::SafeString("CarryBoxItem"), 1, 0, 0);
    mBody->setContactPointInfo(mBodyContactPointInfo);

    mFlags.change(Flag::IsMenu, is_menu);
    mIndex = index;
}

void CarryBoxItemSlot::setActor(ksys::act::Actor* actor, bool is_menu, s32 index) {
    mIndex = index;

    mActorBody = actor->getMainBody();
    mScale = ksys::act::InfoData::instance()->getScale(actor->getName().cstr());

    if (mActorBody)
        mActorContactPointInfo = mActorBody->getContactPointInfo();

    mLink.acquire(actor, false);

    mFlags.makeAllZero();
    mFlags.change(Flag::IsFairy, ksys::act::hasTag(actor, ksys::act::tags::Fairy));
    mFlags.change(Flag::IsTypeInsect, ksys::act::hasTag(actor, ksys::act::tags::TypeInsect));
    mFlags.change(Flag::PutScatter, ksys::act::hasTag(actor, ksys::act::tags::PutScatter));
    mFlags.change(Flag::PutAndFly, ksys::act::hasTag(actor, ksys::act::tags::PutAndFly));
    mFlags.change(Flag::IsMenu, is_menu);

    mBodyContactPointInfo->clearLayers();
}

bool CarryBoxItemSlot::getActorName(sead::FixedSafeString<64>* out) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mLink, &accessor))
        return false;

    out->copy(accessor.getName());
    return true;
}

// NON_MATCHING: pure codegen difference. The floating point registers are allocated and the
// instructions are scheduled differently, the flag word is reloaded where the original keeps it,
// and the marker scale/alpha bounds are clamped with the non-NaN-propagating maximum and minimum
// instructions where the original uses the NaN-propagating ones. The same matrix is built and the
// same fields receive the same values.
void CarryBoxItemSlot::attachActor(ksys::act::Actor* actor) {
    if (mFlags.isOn(Flag::IsMenu)) {
        mBody->setTransform(actor->getMtx());
    } else {
        mBody->addToWorld();

        sead::Matrix34f mtx;
        if (auto* mgr = PlayerCarryBoxMgr::instance();
            mgr != nullptr && mgr->getCarryBoxMtx(&mtx)) {
            const sead::Vector3f pos = mtx.getTranslation();

            sead::Vector3f put_offset;
            mCarriedItemSlots->getItemPutOffset(&put_offset, mIndex);
            sead::Vector3f put_rotate;
            mCarriedItemSlots->getItemPutRotate(&put_rotate, mIndex);

            // The item is laid out relative to the player's transform when it is available.
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::PlayerInfo::getPlayerMaybe(&accessor);
            if (accessor.hasProc())
                mtx = accessor.getActorMtx();

            put_offset.rotate(mtx);
            mtx.m[0][3] = pos.x + put_offset.x;
            mtx.m[1][3] = pos.y + put_offset.y;
            mtx.m[2][3] = pos.z + put_offset.z;

            // Rotate the matrix in place; the translation that was just computed is kept.
            sead::Matrix33f rot;
            rot.makeR(put_rotate);
            sead::Matrix34CalcCommon<f32>::multiply(mtx, mtx, rot);
        } else {
            mtx = actor->getMtx();
        }
        mBody->setTransform(mtx);
    }

    mBody->setLinearVelocity(sead::Vector3f::zero);
    mBody->setAngularVelocity(sead::Vector3f::zero);
    mBody->setContactAll();
    mBody->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    mBody->setGravityFactor(0.1f);

    ksys::act::disableAllAttClients(actor);

    if (auto* physics = actor->getPhysics()) {
        physics->removeFromWorld();
        if (!mFlags.isOn(Flag::IsMenu))
            physics->addRigidBodyNode(mBodyNode);
    }

    mDemoIndex = -1;
    actor->setModelBindInfo(this);

    sead::BoundBox3f box;
    actor->getModel()->calcBoundAABB(&box, true);
    mCenter = box.getCenter();
    mRadius = sead::Vector3f(box.getSizeX(), box.getSizeY(), box.getSizeZ()).length() * 0.5f;

    mItemScale = 1.0f;
    if (auto* mgr = PlayerCarryBoxMgr::instance()) {
        const f32 min_scale = sead::Mathf::max(mgr->mPutMarkerScale.x, 0.01f);
        const f32 max_scale = sead::Mathf::max(min_scale + 0.01f, mgr->mPutMarkerScale.y);
        const f32 min_alpha = sead::Mathf::max(mgr->mPutMarkerAlpha.x, 0.01f);
        const f32 max_alpha = sead::Mathf::max(min_alpha + 0.01f, mgr->mPutMarkerAlpha.y);
        const f32 radius = sead::Mathf::max(mRadius, 0.001f);
        const f32 ratio = sead::Mathf::min((radius - min_scale) / (max_scale - min_scale), 1.0f);
        mItemScale = sead::lerp(min_alpha, max_alpha, ratio) / radius;
    }

    mGravityScale = 1.0f;
    if (!sead::Mathf::isNan(mItemScale) && mItemScale > 0.0f &&
        sead::Mathf::abs(mItemScale) <= sead::Mathf::maxNumber())
        mGravityScale = mItemScale;

    mDemoProgress = 0.0f;
    mFlags.reset(Flag::IsCookingEffectActive);
}

// NON_MATCHING: pure codegen difference. The floating point registers are allocated and the
// instructions are scheduled differently, and one extra register is set up before the
// makeMtxFromForwardAndUp call (the callee does not read it). The same fields receive the same
// values and the same calls are made in the same order.
void CarryBoxItemSlot::detachActor(ksys::act::Actor* actor) {
    if (!mLink.hasProcById(actor))
        return;

    actor->clearModelBindInfo(this);

    mBody->removeFromWorld();

    mBodyNode->erase();
    mLink.reset();

    if (actor) {
        actor->setModelOpacity(1.0f);

        auto* cc = actor->getCharacterController();
        if (cc) {
            // Stand the actor up, facing the direction the item body was pointing.
            sead::Matrix34f mtx;
            mBody->getTransform(&mtx);
            sead::Vector3f forward = mtx.getBase(2);
            forward.normalize();
            ksys::util::makeMtxFromForwardAndUp(&mtx, forward, sead::Vector3f::ey,
                                                mBody->getPosition());
            cc->setMtxForWarp(mtx);
            cc->setVelocity(sead::Vector3f::zero);
        } else if (mActorBody) {
            mActorBody->setLinearVelocity(mActorBody->getLinearVelocity());
            mActorBody->setAngularVelocity(mActorBody->getAngularVelocity());
            mActorBody->setLinearDamping(1.0f);
            mActorBody->setAngularDamping(1.0f);
            mActorBody->setGravityFactor(1.0f);
            mActorBody->setContactPointInfo(mActorContactPointInfo);
        }

        if (mFlags.isOn(Flag::DeleteLater)) {
            actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            if (cc) {
                cc->setVelocity(sead::Vector3f::zero);
                cc->setGravityFactor(0.0f);
            } else if (mActorBody) {
                mActorBody->setLinearVelocity(sead::Vector3f::zero);
                mActorBody->setAngularVelocity(sead::Vector3f::zero);
                mActorBody->setGravityFactor(0.0f);
            }
        } else {
            actor->getScale() = sead::Vector3f::ones * mScale;
            ksys::act::ActorLimiter::instance()
                ->get(ksys::act::ActorLimiter::Category::DroppedItems)
                .addActor(actor, true);

            if (auto* physics = actor->getPhysics()) {
                physics->addToWorld();
                physics->applyRigidBodyParams();
            }

            ksys::act::enableAllAttClients(actor);

            bool emitted = false;
            if (auto* mgr = ksys::reaction::ReactionMgr::instance()) {
                if (auto* emitter = mgr->getSLinkEmitter())
                    emitted = emitter->emitOutCarryBoxLand(actor);
            }
            if (!emitted) {
                if (auto* unit = actor->getContactReactionUnit())
                    unit->startFieldReaction();
            }
        }
    }

    mActorBody = nullptr;
    mActorContactPointInfo = nullptr;
}

void CarryBoxItemSlot::removeBodyFromWorld() {
    mBody->setGravityFactor(0.0f);
    mBody->setContactAll();
    mBody->removeFromWorld();
    mFlags.set(Flag::BodyRemovedFromWorld);
}

bool CarryBoxItemSlot::finalizeBodyAndIsFree() {
    mBodyNode->erase();

    if (!mBody)
        return false;

    if (!mBody->removeFromWorldAndResetLinks())
        return false;

    return !mLink.hasProc();
}

void CarryBoxItemSlot::release(bool delete_actor) {
    if (mFlags.isOn(Flag::Released))
        return;

    mBody->removeFromWorld();
    mBodyNode->erase();

    if (delete_actor) {
        mFlags.set(Flag::DeleteLater);
        mBody->removeFromWorld();
        mBodyNode->erase();

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mLink, &accessor))
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

        mFlags.set(Flag::Released);
        mFlags.set(Flag::DeleteLater);
    }

    mFlags.set(Flag::Released);
}

void CarryBoxItemSlot::releaseAndDeleteActor(bool delete_immediately) {
    mBody->removeFromWorld();
    mBodyNode->erase();

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor)) {
        if (delete_immediately)
            accessor.deleteEx(ksys::act::BaseProc::DeleteReason::Normal);
        else
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    mFlags.set(Flag::Released);
    mFlags.set(Flag::DeleteLater);
}

bool CarryBoxItemSlot::isActor(ksys::act::BaseProc* proc) const {
    return mLink.hasProcById(proc);
}

bool CarryBoxItemSlot::isActorLink(const ksys::act::BaseProcLink& link) const {
    return mLink == link;
}

bool CarryBoxItemSlot::hasSameActorName(const ksys::act::Actor* actor) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mLink, &accessor))
        return false;

    return accessor.getName() == actor->getName();
}

bool CarryBoxItemSlot::hasSameActorNameAsLink(const ksys::act::BaseProcLink& link) {
    ksys::act::ActorLinkConstDataAccess accessor1;
    ksys::act::ActorLinkConstDataAccess accessor2;

    if (!ksys::act::acquireActor(&mLink, &accessor1))
        return false;

    if (!ksys::act::acquireActor(const_cast<ksys::act::BaseProcLink*>(&link), &accessor2))
        return false;

    return accessor1.getName() == accessor2.getName();
}

void CarryBoxItemSlot::startDemo() {
    mBody->setGravityFactor(0.0f);
    mBody->setContactAll();
    mBody->removeFromWorld();
    mBody->setLinearVelocity(sead::Vector3f::zero);
    mBody->setAngularVelocity(sead::Vector3f::zero);

    mDemoStartTime = sead::GlobalRandom::instance()->getF32() * 20.0f + 10.0f;
    mDemoDuration = sead::GlobalRandom::instance()->getF32() * 20.0f + 50.0f;
}

void CarryBoxItemSlot::sleepActor() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor) && accessor.isStateCalc())
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

void CarryBoxItemSlot::wakeActor() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor) && accessor.isStateSleep())
        accessor.setProperties(0, accessor.getActorMtx(), nullptr, nullptr, nullptr, false, 3, -1);
}

void CarryBoxItemSlot::getBodyTransform(sead::Matrix34f* out) {
    if (mCarriedItemSlots->isLaunched() && mActorBody)
        mActorBody->getTransform(out);
    else if (mBody)
        mBody->getTransform(out);
}

void CarryBoxItemSlot::getBodyPosAndRot(sead::Vector3f* out_pos, sead::Quatf* out_rot) {
    if (mCarriedItemSlots->isLaunched() && mActorBody)
        mActorBody->getPositionAndRotation(out_pos, out_rot);
    else if (mBody)
        mBody->getPositionAndRotation(out_pos, out_rot);
}

// NON_MATCHING: pure codegen difference. The carry box demo check is scheduled before the flag
// test, the contact point check is materialised into a boolean, and the transform copy is lowered
// with a different copying strategy. The same calls are made and the same fields receive the same
// values.
void CarryBoxItemSlot::updateItemActor(ksys::act::Actor* actor) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mCarriedItemSlots || !mgr)
        return;

    if (mFlags.isOn(Flag::IsCookingEffectActive)) {
        if (!mCarriedItemSlots->isInActiveCarryBoxDemo()) {
            mFlags.reset(Flag::IsCookingEffectActive);
            if (mEffect.isValid())
                mEffect.fadeXLink();
        }
    } else if (mCarriedItemSlots->isInActiveCarryBoxDemo()) {
        mFlags.set(Flag::IsCookingEffectActive);
        if (mFlags.isOn(Flag::IsFairy))
            ksys::xlink::xlinkSearchAndEmit(actor, "Cooking", ksys::xlink::SearchType::Both,
                                            &mEffect);
    }

    if (mCarriedItemSlots->isLaunched()) {
        f32 scale = actor->getScale().x;
        const f32 delta = ksys::VFR::instance()->getDeltaFrame() * 0.05f;
        sead::Mathf::chase(&scale, mScale, delta);
        if (actor->getScale().x != scale)
            actor->getScale() = sead::Vector3f(scale, scale, scale);
    } else if (!mFlags.isOn(Flag::BodyRemovedFromWorld)) {
        const f32 scale = mCarriedItemSlots->calcItemScale(mGravityScale * mRadius) * mGravityScale;
        if (actor->getScale().x != scale) {
            actor->getScale() = sead::Vector3f(scale, scale, scale);
            mItemScale = scale;
        }
    }

    if (!actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::PlayerControl)) {
        if (mgr->isDemoActive()) {
            const f32 progress = mgr->getItemDemoProgress(actor);
            if (mDemoProgress != progress) {
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->setCookRatio(actor->getModel(),
                                                                                progress);
                mDemoProgress = progress;
            }
        } else {
            auto* info = mBodyContactPointInfo;
            if ((info->getNumContactPoints() != 0 && info->begin() != info->end()) ||
                (mFlags.isOn(Flag::PutAndFly) && mCarriedItemSlots->isLaunched() &&
                 !mgr->isPutMarkerEnabled())) {
                actor->getScale() = sead::Vector3f::ones * mScale;
                mgr->removeItemByLink(&mLink, false);
                mCarriedItemSlots->removeItemActor(actor);
                detachActor(actor);
                if (!mFlags.isOn(Flag::Released)) {
                    mBody->removeFromWorld();
                    mBodyNode->erase();
                    mFlags.set(Flag::Released);
                }
            }
        }
    }

    if (!mCarriedItemSlots->isLaunched()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        const sead::Matrix34f& player_mtx = accessor.getActorMtx();

        sead::Vector3f translation = player_mtx.getTranslation();
        sead::Vector3f pos = sead::Vector3f::zero;
        if (mBody)
            mBody->getPosition(&pos);

        sead::Matrix34f mtx = player_mtx;
        mtx.m[0][3] = translation.x;
        mtx.m[1][3] = pos.y;
        mtx.m[2][3] = translation.z;

        if (auto* cc = actor->getCharacterController())
            cc->setMtxForWarp(mtx);
        else if (mActorBody)
            mActorBody->setTransform(mtx);
    } else {
        const s32 contact_delay = mgr->getItemContactDelay();
        const f32 t = mTimeSinceLaunch + 1.0f;
        mTimeSinceLaunch = t;
        if (static_cast<f32>(contact_delay) < t) {
            if (mActorBody)
                mActorBody->setContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
            if (mBody)
                mBody->setContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
        }
    }
}

// NON_MATCHING: pure codegen difference. The matrix arithmetic and the construction of the
// transform use a different register allocation and instruction scheduling, the identity matrix is
// loaded through its address instead of straight from its constant data, and the maximum is
// computed with the NaN-propagating variant. The same computation is performed and the same fields
// are written.
bool CarryBoxItemSlot::update(ksys::act::Actor* actor) {
    if (mFlags.isOn(Flag::Released))
        return false;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return false;

    if (!mCarriedItemSlots || !mCarriedItemSlots->calcItemMtx(&mMtx, mIndex)) {
        mMtx = sead::Matrix34f::ident;
        return false;
    }

    sead::Vector3f center = mCenter * mItemScale;
    center.rotate(mMtx);
    const sead::Vector3f translation = mMtx.getTranslation() - center;

    if (!mFlags.isOn(Flag::IsMenu)) {
        if (!mgr->isReturningItems()) {
            auto* player = ksys::act::ActorSystem::instance()->getPlayerIPlayer();
            actor->getModel()->setXluZPrePassID(
                reinterpret_cast<uintptr_t>(player->getActorDirect()) & 0xffff);
            actor->setModelOpacity(player->getModelOpacity());
        } else {
            f32 factor = 0.75f;
            if (auto* vfr = ksys::VFR::instance())
                factor = std::pow(0.75f, vfr->getDeltaFrame());

            mItemScale = sead::Mathf::max(mItemScale * factor, 0.01f);
            actor->getScale() = sead::Vector3f(mItemScale, mItemScale, mItemScale);
        }
    }

    mMtx.setTranslation(translation);
    actor->getMtx() = mMtx;
    actor->nullsub_4648();
    mBody->changePositionAndRotation(mMtx);
    return true;
}

}  // namespace uking
