#include "Game/Actor/Action/actionGanonAttackWithEmitChemical.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include <prim/seadBitUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

GanonAttackWithEmitChemical::GanonAttackWithEmitChemical(const InitArg& arg)
    : GanonWeaponNearAttack(arg), mAttackSE() {}

GanonAttackWithEmitChemical::~GanonAttackWithEmitChemical() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy || !mEmitNum_s)
        return;

    for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
        sead::FormatFixedSafeString<32> key("%s%d", mEmitPartsName_s.cstr(), i);
        auto* parts = enemy->getPartsActorList();
        if (ksys::act::getActorPartsActor(parts, key).hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, key), &accessor);
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
        ksys::act::removeActorPartsActorRef(parts, key);
    }
}

// NON_MATCHING: Clang keeps the base InstParamPack vptr store before Buffer::clear, which
// only clears the buffer, and assigns different registers to the parts list and actor names.
bool GanonAttackWithEmitChemical::init_(sead::Heap* heap) {
    if (!GanonWeaponNearAttack::init_(heap))
        return false;
    if (uking::ai::isActorSpawnBlocked())
        return true;

    uking::act::ActorInstParams params;
    params->add(*mEmitAttackPower_s, "AttackPower");
    params->add(*mScaleTime_s, "ScaleTime");
    params->add(*mEmitMinDamage_s, "AtMinDamage");
    params->add(*mChildCreateLimit_s, "CreateLimit");

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return true;

    auto* parts = enemy->getPartsActorList();
    for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
        sead::FormatFixedSafeString<32> key("%s%d", mEmitPartsName_s.cstr(), i);
        auto* proc = ksys::act::ActorCreator::instance()->createActor(
            mEmitActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &params, true, false);
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(proc)) {
            ksys::act::addActorPartsActorRef(parts, key, heap);
            ksys::act::setActorPartsActor(parts, key, actor);
        }
    }
    return true;
}

void GanonAttackWithEmitChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonWeaponNearAttack::enter_(params);
    mEmittedCount = 0;
    mEmitTimer.reset(*mEmitStartFrame_s, 0.0f);
    mAttackStarted = false;
    mEmissionInterrupted = false;
    mAttackSEStarted = false;
    mEmitBoneMtx.makeIdentity();
}

void GanonAttackWithEmitChemical::leave_() {
    GanonWeaponNearAttack::leave_();
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    if (!enemy->isAnyWeaponGuardJust()) {
        const auto* life = enemy->getLife();
        if ((!life || *life != 0) && !isActorGoingBackToRootAi())
            return;
    }
    stopEmitting();
}

void GanonAttackWithEmitChemical::loadParams_() {
    GanonWeaponNearAttack::loadParams_();
    getStaticParam(&mEmitNum_s, "EmitNum");
    getStaticParam(&mEmitInterval_s, "EmitInterval");
    getStaticParam(&mEmitAttackPower_s, "EmitAttackPower");
    getStaticParam(&mEmitMinDamage_s, "EmitMinDamage");
    getStaticParam(&mChildCreateLimit_s, "ChildCreateLimit");
    getStaticParam(&mEmitOffsetFromParent_s, "EmitOffsetFromParent");
    getStaticParam(&mEmitIntervalDist_s, "EmitIntervalDist");
    getStaticParam(&mEmitIntervalRotate_s, "EmitIntervalRotate");
    getStaticParam(&mEmitScale_s, "EmitScale");
    getStaticParam(&mEmitMaxScale_s, "EmitMaxScale");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mEmitStartFrame_s, "EmitStartFrame");
    getStaticParam(&mEmitAngleFromParent_s, "EmitAngleFromParent");
    getStaticParam(&mEmitActorSpeedRotate_s, "EmitActorSpeedRotate");
    getStaticParam(&mEmitActorName_s, "EmitActorName");
    getStaticParam(&mEmitBaseBoneName_s, "EmitBaseBoneName");
    getStaticParam(&mEmitPartsName_s, "EmitPartsName");
    getStaticParam(&mCallSEKeyAtAtOn_s, "CallSEKeyAtAtOn");
    getStaticParam(&mEmitActorSpeed_s, "EmitActorSpeed");
    getStaticParam(&mEmitBoneRotateOffset_s, "EmitBoneRotateOffset");
}

// NON_MATCHING: The AS string occupies a different stack slot. Clang materialises the burst
// count comparison as a boolean before branching on it.
void GanonAttackWithEmitChemical::calc_() {
    GanonWeaponNearAttack::calc_();
    auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor);
    if (!boss || boss->mStateFlags.isOffBit(8))
        return;

    sead::SafeString as_name;
    if (uking::ai::checkASAttackEventStart(mActor, &as_name, 0, 0) && !mAttackStarted) {
        mAttackStarted = true;
        mEmitTimer.reset(*mEmitStartFrame_s);
        if (!mCallSEKeyAtAtOn_s.isEmpty()) {
            ksys::xlink::xlinkSearchAndEmit(mActor, mCallSEKeyAtAtOn_s.cstr(),
                                            ksys::xlink::SearchType::SLink, &mAttackSE);
            mAttackSEStarted = true;
        }
    }

    bool interrupt = uking::act::isSlowTimeActiveMaybe();
    if (!interrupt) {
        const s32 count = uking::act::getNumAttackInfo(mActor);
        for (s32 i = 0; i < count; ++i) {
            const auto* hit = uking::act::getAttackInfo(mActor, i);
            if (hit && (hit->mFlags & 2)) {
                interrupt = true;
                break;
            }
        }
    }
    if (interrupt) {
        mEmissionInterrupted = true;
        stopEmitting();
    }

    if (!mAttackStarted)
        return;

    mEmitTimer.update();
    if (mEmitTimer.value <= sead::Mathf::epsilon()) {
        if (*mEmitInterval_s >= 1) {
            if (*mEmitNum_s > mEmittedCount) {
                emitChemicalActor(mEmittedCount);
                mEmitTimer.reset(static_cast<f32>(*mEmitInterval_s));
                ++mEmittedCount;
            }
        } else if (*mEmitNum_s > mEmittedCount) {
            // With no interval the entire burst is requested on every active frame.
            for (u32 i = 0; i < u32(*mEmitNum_s); ++i)
                emitChemicalActor(i);
        }
    }
}

void GanonAttackWithEmitChemical::stopEmitting() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
            sead::FormatFixedSafeString<32> key("%s%d", mEmitPartsName_s.cstr(), i);
            auto* parts = enemy->getPartsActorList();
            if (!ksys::act::getActorPartsActor(parts, key).hasProc())
                continue;
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, key), &accessor);
            if (accessor.isStateCalc())
                accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    if (!mCallSEKeyAtAtOn_s.isEmpty() && mAttackSEStarted &&
        mAttackSE.isValid(s32(ksys::xlink::SearchType::SLink))) {
        mAttackSE.fadeXLink();
    }
}

namespace {
void rotateAboutY(sead::Vector3f& vec, f32 angle) {
    sead::Quatf rotation;
    rotation.setAxisRadian(sead::Vector3f::ey, angle);
    sead::Matrix33f mtx;
    mtx.fromQuat(rotation);
    vec.rotate(mtx);
}
}  // namespace

// NON_MATCHING: Clang loads the base rotation after the trigonometric calls, spills the
// rotated offset rather than its matrix components and uses a smaller frame. The original
// also passes an unused extra argument to makeMtxFromForwardAndUp.
void GanonAttackWithEmitChemical::emitChemicalActor(u32 index) {
    if (uking::act::isSlowTimeActiveMaybe() || mEmissionInterrupted)
        return;

    sead::Vector3f pos;
    getEmitPos(&pos);
    sead::Matrix34f base = mActor->getMtx();
    if (!mEmitBaseBoneName_s.isEmpty()) {
        // Only the first shot samples the bone. Without a model it keeps the actor pose
        // and leaves the cached matrix unchanged for subsequent shots.
        if (index != 0) {
            base = mEmitBoneMtx;
            pos = base.getTranslation();
        } else if (auto* model = mActor->getModel()) {
            // A configured bone must exist: the original uses both indices without checking
            // for the invalid key returned by searchBone.
            const auto key =
                sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mEmitBaseBoneName_s));
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&base,
                                                                                    key.bone_index);
            mEmitBoneMtx = base;
            pos = base.getTranslation();
        }
    }

    sead::Matrix33f rotation;
    rotation.makeR(*mEmitBoneRotateOffset_s);
    rotation.setMul(base, rotation);
    const sead::Vector3f scale(*mEmitMaxScale_s, *mEmitMaxScale_s, *mEmitMaxScale_s);
    const f32 distance = getEmitDistance() + index * *mEmitIntervalDist_s;
    sead::Vector3f offset(0.0f, 0.0f, distance);
    offset.rotate(rotation);
    rotateAboutY(offset, *mEmitAngleFromParent_s + index * *mEmitIntervalRotate_s);
    pos += offset;

    auto hit_pos = pos;
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    auto start = pos;
    start.y += 6.0f;
    query.setStartAndDisplacementScaled(start, {0.0f, -1.0f, 0.0f}, 12.0f);
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        query.getHitPosition(&hit_pos);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    for (s32 i = 0; i < *mEmitNum_s * 2; ++i) {
        sead::FormatFixedSafeString<32> key("%s%d", mEmitPartsName_s.cstr(), i);
        auto* parts = enemy->getPartsActorList();
        if (!ksys::act::getActorPartsActor(parts, key).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, key), &accessor);
        if (!accessor.isStateSleep())
            continue;

        sead::Matrix34f mtx;
        ksys::util::makeMtxFromForwardAndUp(&mtx, offset, sead::Vector3f::ey, hit_pos);
        auto velocity = *mEmitActorSpeed_s;
        velocity.rotate(mtx);
        rotateAboutY(velocity, index * *mEmitActorSpeedRotate_s);
        accessor.setProperties(mtx, &velocity, nullptr, &scale, false, 0, -1);
        break;
    }
}

void GanonAttackWithEmitChemical::getEmitPos(sead::Vector3f* pos) const {
    mActor->getMtx().getTranslation(*pos);
}

f32 GanonAttackWithEmitChemical::getEmitDistance() const {
    return *mEmitOffsetFromParent_s;
}

}  // namespace uking::action
