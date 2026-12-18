#include "Game/Actor/AI/aiSnowBallNormal.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actSpeedTerrorEmitter.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
/// Message sent to the actor when it is hit by an observer action; the snowball breaks.
constexpr u32 cBreakMessageType = 0x03000009;
/// Name of the child state the snowball switches to when it breaks.
constexpr const char* cBreakChildName = "壊れる";
/// Tag of the actors whose contacts with the snowball do not count as snow. Only the hash of the
/// tag is known.
constexpr u32 cIgnoreSnowContactTag = 0xc1b8f3f0;
}  // namespace

SnowBallNormal::SnowBallNormal(const InitArg& arg) : FixableLiftable(arg) {}

SnowBallNormal::~SnowBallNormal() = default;

bool SnowBallNormal::init_(sead::Heap* heap) {
    return FixableLiftable::init_(heap);
}

void SnowBallNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    FixableLiftable::enter_(params);
}

void SnowBallNormal::leave_() {
    FixableLiftable::leave_();
}

bool SnowBallNormal::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cBreakMessageType && !isCurrentChild(cBreakChildName)) {
        changeChild(cBreakChildName, nullptr);
        return true;
    }
    return FixableLiftable::handleMessage_(message);
}

void SnowBallNormal::updateScale() {
    ksys::act::Actor* actor = mActor;
    const f32 min = *mScaleMin_s;
    f32 scale = actor->getScale().x;
    if (scale < min)
        scale = min;
    else if (scale > *mScaleMax_s)
        scale = *mScaleMax_s;

    mFixedScale = scale;
    actor->getScale() = sead::Vector3f(scale, scale, scale);
}

// NON_MATCHING: codegen only. The same calls, values and branches are used in both, but this build
// assigns the this pointer and the actor to the opposite callee-saved registers, recomputes the
// address of the drop table's name string instead of keeping it in a register (the original saves
// one more register for it), and schedules the three word copies of the actor's position
// differently.
void SnowBallNormal::resetLiftState() {
    FixableLiftable::resetLiftState();
    updateScale();

    ksys::act::Actor* actor = mActor;
    ksys::phys::RigidBody* body = actor->getMainBody();
    if (body) {
        // Characters may no longer stand on the snowball.
        body->setNoCharStandingOn(true);
        if (mFixedScale > 0.0f)
            mBaseMass = body->getMass() / sead::Mathf::pow(mFixedScale, 3.0f);
    }

    mPrevPos = actor->getMtx().getTranslation();

    // The drops are suppressed until the snowball has grown enough for the item it drops to fit
    // into it.
    if (auto* drop_data = sead::DynamicCast<uking::act::DropData>(actor->getDropData())) {
        const sead::SafeString& name = drop_data->getFirstDropName();
        if (name.getStringTop()[0] == sead::SafeString::cNullChar) {
            mDropItemHalfSize = 0.0f;
        } else {
            mDropItemHalfSize = ksys::act::InfoData::instance()->getAabbNormHalf(name.cstr());
            if (mDropItemHalfSize > 0.0f && !mDropsEnabled &&
                actor->getScale().x >= mDropItemHalfSize + *mItemDropSetScaleOffset_s) {
                if (auto* other = sead::DynamicCast<uking::act::DropData>(actor->getDropData())) {
                    other->mFlags.reset(uking::act::DropData::Flag::SuppressDrops);
                    mDropsEnabled = true;
                }
            }
            if (!mDropsEnabled)
                drop_data->mFlags.set(uking::act::DropData::Flag::SuppressDrops);
        }
    }

    // Once the snowball is released, its terror has to be emitted based on its speed.
    if (auto* emitter = uking::act::getSpeedTerrorEmitter(actor))
        emitter->mFlags.set(uking::act::SpeedTerrorEmitter::UseSpeedTerror);
}

// NON_MATCHING: codegen only. The same calls, values and branches are used in both, but the
// original pre-checks the contact point loop with the begin iterator alone while this build also
// constructs the end iterator for the pre-check, places the loop body at the end of the function
// instead of in-line, combines the last two conditions with a logical "and" of inverted
// comparisons instead of an "or", and merges the two FixableLiftable::calc_() paths into a tail
// branch instead of a call; the stack slots and registers differ as well.
void SnowBallNormal::calc_() {
    ksys::act::Actor* actor = mActor;
    f32 scale = actor->getScale().x;
    ksys::phys::RigidBody* body = actor->getMainBody();
    if (!body) {
        FixableLiftable::calc_();
        return;
    }

    // Rolling over snow makes the snowball grow; contacts with the actor tagged below and with
    // anything that is not snow do not count.
    bool touched_snow = false;
    if (!actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent)) {
        if (auto* info = body->getContactPointInfo(); info && info->getNumContactPoints() != 0) {
            ksys::act::ActorLinkConstDataAccess accessor;
            for (auto it = info->begin(); it != info->end(); ++it) {
                const ksys::phys::ContactPoint* point = *it;
                if (auto* other = point->body_b) {
                    auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(other->getUserTag());
                    if (tag) {
                        tag->acquireActor(&accessor);
                        if (accessor.hasProc() && accessor.hasTag(cIgnoreSnowContactTag))
                            continue;
                    }
                }

                const auto material = point->material_mask_b.getMaterial();
                if (material == ksys::phys::Material::Snow ||
                    material == ksys::phys::Material::HeavySnow)
                    touched_snow = true;
            }
        }
    }

    const sead::Vector3f pos = actor->getMtx().getTranslation();

    if (touched_snow && scale < *mScaleMax_s) {
        const f32 distance = (pos - mPrevPos).length();
        if (distance >= *mScaleIncreaseDistance_s)
            scale += distance * *mScaleRate_s;
    }

    if (auto* chem = actor->getChemicalObject(0)) {
        scale *= chem->getScaleMultiplier();
        if (scale < *mScaleMin_s)
            scale = *mScaleMin_s;
        else if (scale > *mScaleMax_s)
            scale = *mScaleMax_s;
    }

    actor->getScale() = sead::Vector3f(scale, scale, scale);

    // While the snowball is smaller than its original size, its mass is approximated from the
    // value recorded when the lift state was reset; the impulse needed to damage it is scaled
    // accordingly.
    const f32 mass = body->getMass();
    if (mBaseMass > 0.0f) {
        const f32 scaled_mass = scale < 1.0f ? scale * scale * mBaseMass : mass;
        if (auto* damage_mgr = sead::DynamicCast<uking::act::DamageMgr>(actor->getDamageMgr())) {
            f32 ratio = scaled_mass / mBaseMass;
            if (ratio < *mMinImpulseRatio_s)
                ratio = *mMinImpulseRatio_s;
            damage_mgr->setImpulseThresholdScale(ratio);
        }
    }

    // The actor tells nearby actors about itself while it is big and fast enough; the velocity is
    // converted to the distance covered in one frame first.
    sead::Vector3f velocity;
    body->getLinearVelocity(&velocity);
    velocity *= 1.0f / 30.0f;

    if (scale >= *mSendSignalScaleTh_s && velocity.length() >= *mSendSignalLinearVelTh_s)
        actor->emitBasicSigOn();

    mPrevPos = pos;

    // The actor can only be grabbed while it is not too big; below a certain size, grabbing is
    // enabled again.
    if (scale >= *mCarryScaleLimit_s) {
        ksys::act::disableAllAttClients(actor);
    } else if (scale <= *mCarryScaleLimit_s - *mAttReturnOnOffset_s) {
        if (!ksys::act::isAttClientEnabled(actor, "Grab"))
            ksys::act::enableAllAttClients(actor);
    }

    if (mDropItemHalfSize > 0.0f && !mDropsEnabled &&
        scale >= mDropItemHalfSize + *mItemDropSetScaleOffset_s) {
        if (auto* drop_data = sead::DynamicCast<uking::act::DropData>(actor->getDropData())) {
            drop_data->mFlags.reset(uking::act::DropData::Flag::SuppressDrops);
            mDropsEnabled = true;
        }
    }

    // Once the snowball has shrunk back to the size of the item it drops, or while it is
    // submerged, it breaks.
    bool broken = mDropsEnabled && mDropItemHalfSize > 0.0f &&
                  scale <= mDropItemHalfSize + *mItemDropDeleteScaleOffset_s;
    const f32 depth =
        actor->getInWater() ? actor->getWaterSurfaceY() - actor->getMtx().getTranslation().y : 0.0f;
    if (broken || depth >= scale) {
        changeChild(cBreakChildName, nullptr);
        return;
    }

    FixableLiftable::calc_();
}

void SnowBallNormal::loadParams_() {
    FixableLiftable::loadParams_();
    getStaticParam(&mScaleRate_s, "ScaleRate");
    getStaticParam(&mScaleMax_s, "ScaleMax");
    getStaticParam(&mCarryScaleLimit_s, "CarryScaleLimit");
    getStaticParam(&mSendSignalLinearVelTh_s, "SendSignalLinearVelTh");
    getStaticParam(&mSendSignalScaleTh_s, "SendSignalScaleTh");
    getStaticParam(&mScaleMin_s, "ScaleMin");
    getStaticParam(&mDeleteUnderWaterDepth_s, "DeleteUnderWaterDepth");
    getStaticParam(&mMaxImpulseMassRate_s, "MaxImpulseMassRate");
    getStaticParam(&mAttReturnOnOffset_s, "AttReturnOnOffset");
    getStaticParam(&mScaleIncreaseDistance_s, "ScaleIncreaseDistance");
    getStaticParam(&mItemDropSetScaleOffset_s, "ItemDropSetScaleOffset");
    getStaticParam(&mItemDropDeleteScaleOffset_s, "ItemDropDeleteScaleOffset");
    getStaticParam(&mMinImpulseRatio_s, "MinImpulseRatio");
}

}  // namespace uking::ai
