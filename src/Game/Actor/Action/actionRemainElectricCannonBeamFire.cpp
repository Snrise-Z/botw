#include "Game/Actor/Action/actionRemainElectricCannonBeamFire.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

/// The effects this action emits: the beam itself, the hit effect and the effect that is shown
/// while the safe area blocks the beam. "AttackBeam" is used both when the beam appears (index 0)
/// and while calc_ moves it around (index 3), which is why those two entries are the same name.
const char* const cEffectNames[] = {"AttackBeam", "Thunder_Hit", "Thunder_Invalidity",
                                    "AttackBeam"};

/// How long the beam stays at a position before it moves on.
constexpr f32 cBeamMoveInterval = 5.0f;

/// xlink2::EventELink::mDelayEmitParam is private and directly follows the Event base, so compute
/// its address instead of accessing the member directly.
xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

/// Whether `handle` points at an event that has not been destroyed yet.
bool isHandleValid(xlink2::Handle& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == u32(handle.getCreateId());
}

/// Points the ELink event held by `handle` at `pos` and gives it a uniform scale of `scale`.
void setEffectParams(xlink2::HandleELink& handle, const sead::Vector3f& pos, f32 scale) {
    if (!isHandleValid(handle))
        return;

    auto* param = getDelayEmitParam(handle.getEvent());
    param->position = pos;
    param->scale.set(scale, scale, scale);
    param->flag1.setBit(2);
}

/// Writes the two components of the emitter's emission scale that flag bit 10 applies (the third
/// component is left as-is).
void setEmissionScale(xlink2::EventELink::DelayEmitParam* param, f32 scale_x, f32 scale_y) {
    // xlink2 still groups the emission-scale vector into an unnamed byte block (right after
    // emissionIntervalScale), so derive it from that field.
    auto& emission_scale = *reinterpret_cast<sead::Vector3f*>(&param->emissionIntervalScale + 4);
    emission_scale.x = scale_x;
    emission_scale.y = scale_y;
    param->flag1.setBit(10);
}

/// Builds the orthonormal basis of the beam: its Y axis points along `dir`, its X axis is
/// perpendicular to `dir` and a reference axis, and the matrix places it at `pos`.
sead::Matrix34f makeBeamMtx(const sead::Vector3f& dir, const sead::Vector3f& pos) {
    sead::Vector3f axis(0.0f, 0.0f, 1.0f);
    if (sead::Mathf::abs(dir.dot(axis)) > 0.999f)
        axis = sead::Vector3f(1.0f, 0.0f, 0.0f);

    sead::Vector3f x_axis = dir.cross(axis);
    x_axis.normalize();
    sead::Vector3f z_axis = x_axis.cross(dir);
    z_axis.normalize();

    sead::Matrix34f mtx;
    mtx.setRow(0, sead::Vector4f(x_axis.x, dir.x, z_axis.x, pos.x));
    mtx.setRow(1, sead::Vector4f(x_axis.y, dir.y, z_axis.y, pos.y));
    mtx.setRow(2, sead::Vector4f(x_axis.z, dir.z, z_axis.z, pos.z));
    return mtx;
}

}  // namespace

RemainElectricCannonBeamFire::RemainElectricCannonBeamFire(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainElectricCannonBeamFire::~RemainElectricCannonBeamFire() = default;

bool RemainElectricCannonBeamFire::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemainElectricCannonBeamFire::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = cBeamMoveInterval;

    const sead::Vector3f pos = *mTargetPos_d;
    updateBeamEffects(pos, false);

    mCounter = 0;

    uking::act::setAtIgnoreObstacle(getActor(), true);
}

void RemainElectricCannonBeamFire::leave_() {
    if (mBeamAtkBody != nullptr && mBeamAtkBody->isAddedToWorld())
        mBeamAtkBody->removeFromWorld();
}

void RemainElectricCannonBeamFire::loadParams_() {
    getStaticParam(&mAtkDamage_s, "AtkDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getDynamicParam(&mIsProtected_d, "IsProtected");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mSafePos_d, "SafePos");
}

// NON_MATCHING: clang loads the `ones` vector earlier than the original, writes the
// Thunder_Invalidity matrix rows in a different order, groups the Thunder_Hit delay-emit scale
// stores differently and loads the two operands of the event create id comparisons in the
// opposite order; the values written are identical.
void RemainElectricCannonBeamFire::updateBeamEffects(const sead::Vector3f& pos, bool is_updating) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    sead::Vector3f dir = pos - actor_pos;
    const f32 dist = dir.normalize();

    auto beam_handle = ksys::eft::searchAndEmitELink(getActor(), cEffectNames[is_updating ? 3 : 0]);
    if (isHandleValid(beam_handle)) {
        const sead::Matrix34f mtx = makeBeamMtx(dir, actor_pos);

        auto* param = getDelayEmitParam(beam_handle.getEvent());
        param->matrix34f = mtx;
        param->scale = sead::Vector3f::ones;
        param->flag1.setBit(3);
    }
    if (isHandleValid(beam_handle))
        setEmissionScale(getDelayEmitParam(beam_handle.getEvent()), 1.0f, dist);

    if (!is_updating) {
        // Inside the safe area the beam is not allowed to hurt anything, so the attack body is
        // never added to the world and the blocked beam is shown instead.
        if (*mIsProtected_d) {
            eft::Effect effect;
            ksys::xlink::xlinkSearchAndEmit(getActor(), "Thunder_Invalidity",
                                            ksys::xlink::SearchType::Both, &effect);

            auto* sound_event = static_cast<xlink2::EventSLink*>(effect.mSLink.getEvent());
            if (sound_event != nullptr &&
                sound_event->getCreateId() == u32(effect.mSLink.getCreateId()))
                sound_event->setPos(pos);

            if (isHandleValid(effect.mELink)) {
                const sead::Matrix34f mtx = makeBeamMtx(dir, pos);

                auto* param = getDelayEmitParam(effect.mELink.getEvent());
                param->matrix34f = mtx;
                param->scale = sead::Vector3f::ones;
                param->flag1.setBit(3);
            }
            return;
        }

        if (mBeamAtkBody == nullptr)
            setupBeamAttackBody();

        if (mBeamAtkBody != nullptr && !mBeamAtkBody->isAddedToWorld()) {
            mBeamAtkBody->setPosition(*mTargetPos_d, ksys::phys::PropagateToLinkedMotions(true));
            mBeamAtkBody->addToWorld();
        }
    }

    auto hit_handle = ksys::eft::searchAndEmitELink(getActor(), "Thunder_Hit");
    setEffectParams(hit_handle, pos, 1.0f);
}

void RemainElectricCannonBeamFire::setupBeamAttackBody() {
    if (mBeamAtkBody != nullptr)
        return;

    auto* body_group = getActor()->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (body_group == nullptr)
        return;

    mBeamAtkBody = sead::DynamicCast<ksys::phys::RigidBodyFromShape>(
        body_group->findBodyByHavokName("BeamAtk"));
    if (mBeamAtkBody == nullptr)
        return;

    auto* sensor = uking::act::getActorAttackSensor(getActor());
    sensor->setAttackParams(0.0f, 0x10, 0xc, *mAtkDamage_s, 100, 0, 0x1e, 0xffffffff, false,
                            *mMinDamage_s, 0xffffffff);

    mBeamAtkBody->setContactLayer(mBeamAtkBody->getContactLayer());
}

// NON_MATCHING: clang builds the ray cast's start and end vectors with a different store schedule
// (it keeps the copied position's Z store separate instead of pairing it with the actor's height,
// and reloads the position for the end vector); the vectors passed to the ray cast are identical.
void RemainElectricCannonBeamFire::calc_() {
    ksys::Timer::update(&mTimer, -1.0f);

    if (mTimer <= 0.0f) {
        if (mCounter > 3)
            return;

        f32 radius = 0.0f;
        if (auto* global = ksys::act::GlobalParameter::instance()) {
            if (global->getGlobalParam())
                radius = global->getGlobalParam()->mGerudoQueenSafetyAreaRadius.ref();
        }

        // Each step moves the beam a quarter turn around the target position.
        sead::Vector3f pos = sead::Vector3f::zero;
        ksys::util::calcCirclePos(&pos, static_cast<f32>(mCounter) * sead::Mathf::pi2() * 0.25f,
                                  radius * 2.5f);
        pos.x += mTargetPos_d->x;
        pos.z += mTargetPos_d->z;

        const sead::Vector3f safe_pos = *mSafePos_d;
        if (sead::Mathf::sqrt(ksys::util::sqXZDistance(pos, safe_pos)) <= radius) {
            sead::Vector3f dir = sead::Vector3f::zero;
            dir.x = pos.x - safe_pos.x;
            dir.z = pos.z - safe_pos.z;
            dir.normalize();
            pos += dir * radius;
        }

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        ksys::phys::enableGroundLayersForRayCast(&query);

        sead::Vector3f ray_start = pos;
        ray_start.y = getActor()->getMtx().getTranslation().y;
        sead::Vector3f ray_end = pos;
        ray_end.y = 0.0f;
        query.setStartAndEnd(ray_start, ray_end);

        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit_pos = sead::Vector3f::zero;
            query.getHitPosition(&hit_pos);
            pos.y = hit_pos.y;
        } else {
            pos.y = mTargetPos_d->y;
        }

        updateBeamEffects(pos, true);

        ++mCounter;
        if (mCounter == 4)
            setFinished();
        else
            mTimer = cBeamMoveInterval;
    }
}

}  // namespace uking::action
