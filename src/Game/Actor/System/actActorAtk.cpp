#include "Game/Actor/System/actActorAtk.h"

#include <math/seadVector.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actTgtSensor.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"

namespace uking::act {

namespace {
/// actActor.h declares Actor::m57 as returning void, but it really returns a bool (it reads
/// ActorFlag2 bit 6). Call it through a bool-returning member pointer so the result can be used.
inline bool actorM57(ksys::act::Actor* actor) {
    using BoolM57 = bool (ksys::act::Actor::*)();
    return (actor->*reinterpret_cast<BoolM57>(&ksys::act::Actor::m57))();
}
}  // namespace

// AttackInfo is defined in this translation unit so that its destructor can be inlined into
// AttackHitListMaybe's destructor.
AttackInfo::AttackInfo() = default;
AttackInfo::~AttackInfo() = default;

ActorAtk::AttackHitListMaybe::~AttackHitListMaybe() = default;

bool ActorAtk::reset() {
    if (mAttackHitList)
        mAttackHitList->reset();

    if (mSensorAttackInfoArray)
        clearSensorAttackInfos(mSensorAttackInfoArray);

    return true;
}

void ActorAtk::resetImpl() {
    if (mAttackHitList)
        mAttackHitList->reset();

    if (mSensorAttackInfoArray)
        clearSensorAttackInfos(mSensorAttackInfoArray);
}

void ActorAtk::copyAttackInfosFrom(ActorAtk* other) {
    if (!mAttackHitList)
        return;
    if (!other->mAttackHitList)
        return;

    mAttackHitList->assign(*other->mAttackHitList);
}

// The original never inlines these into their ActorAtk:: callers; keep them out of line so that
// the generated code matches.
__attribute__((noinline)) void ActorAtk::AttackHitListMaybe::reset() {
    for (s32 i = 0; i < mNumAttackInfos; ++i) {
        attackInfoAt(i).resetFlags();
        attackInfoAt(i).mProcLink.reset();
    }

    mNumAttackInfos = 0;
    mHasSensorContactHit = false;
}

// NON_MATCHING: the destination and source object pointers are assigned to different callee-saved
// registers; the logic, the helper calls and the size are the same.
__attribute__((noinline)) void
ActorAtk::AttackHitListMaybe::assign(const AttackHitListMaybe& other) {
    mNumAttackInfos = other.mNumAttackInfos;

    for (s32 i = 0; i < mNumAttackInfos; ++i) {
        AttackInfo& dst = attackInfoAt(i);
        // The assignment operator takes a non-const reference, but it does not modify the source.
        AttackInfo& src = const_cast<AttackInfo&>(other.attackInfoAt(i));
        dst.mProcLink = src.mProcLink;
        static_cast<HitInfoBaseMaybe&>(dst) = src;
    }
}

// NON_MATCHING: live values are assigned to different registers and the original duplicates the
// lock/unlock calls on the paths where the collision list is empty; the logic and the helper calls
// are identical.
void ActorAtk::AttackHitListMaybe::collectSensorContactHits(
    const sead::Buffer<ksys::phys::CollisionInfo*>& collision_infos, ksys::act::Actor* actor) {
    for (ksys::phys::CollisionInfo* info : collision_infos) {
        if (info->getCollidingBodies().isEmpty())
            continue;

        ksys::phys::CollidingBodies* bodies = info->getCollidingBodies().front();
        info->lock();

        for (; bodies; bodies = info->getCollidingBodies().next(bodies)) {
            auto* sensor_a = sead::DynamicCast<AtkSensor>(bodies->bodies[0]->getUserTag());
            if (!sensor_a)
                continue;

            auto* sensor_b = sead::DynamicCast<AtkSensor>(bodies->bodies[1]->getUserTag());
            if (!sensor_b)
                continue;

            ksys::act::Actor* hit_actor = sensor_a->getActor(nullptr, actor);
            if (!hit_actor)
                continue;

            ksys::act::ActorLinkConstDataAccess accessor;
            sensor_b->acquireActor(&accessor);

            if (accessor.hasProc(hit_actor))
                continue;
            if (actorM57(hit_actor) && !ksys::act::hasTag(hit_actor, 0xdfaad2df))
                continue;

            refreshHitHistory16Entry(&mHitHistory16, sensor_b, sensor_a->mAtkBodyAddCount);
            mHasSensorContactHit = true;
        }

        info->unlock();
    }
}

// NON_MATCHING: the loop bounds checks are emitted in a different order, the hit filter list is
// walked with a slightly different register allocation and one vector store is split; the logic
// and the helper calls are the same.
void ActorAtk::AttackHitListMaybe::addAttackInfo(
    const sead::Buffer<ksys::phys::ContactPointInfo*>& contact_infos, ksys::act::Actor* actor) {
    for (s32 i = 0; i < contact_infos.getSize(); ++i) {
        ksys::phys::ContactPointInfo* info = contact_infos.getBufferPtr()[i];
        if (info->getNumContactPoints() == 0)
            continue;

        for (auto it = info->begin(); it != info->end(); ++it) {
            const ksys::phys::ContactPoint* point = *it;

            auto* target_sensor = sead::DynamicCast<TgtSensor>(point->body_b->getUserTag());
            if (!target_sensor)
                continue;

            auto* attack_sensor = sead::DynamicCast<AtkSensor>(point->body_a->getUserTag());
            if (!attack_sensor)
                continue;

            if (attack_sensor->mDisableDirectHit != 0)
                continue;
            if ((attack_sensor->mAttackType & target_sensor->mAttackTypeMask) == 0)
                continue;

            ksys::act::Actor* hit_actor = attack_sensor->getActor(nullptr, actor);
            if (!hit_actor)
                continue;

            ksys::act::ActorLinkConstDataAccess target_accessor;
            target_sensor->acquireActor(&target_accessor);

            if (target_accessor.hasProc(hit_actor))
                continue;
            if (actorM57(hit_actor) && !ksys::act::hasTag(hit_actor, 0xdfaad2df))
                continue;

            ksys::act::ActorLinkConstDataAccess attack_accessor;
            attack_accessor.acquireActor(target_accessor);

            if (checkActorDamageMgrFlagBit(attack_accessor, attack_sensor->mDirType))
                continue;

            if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(hit_actor)) {
                const auto* gparam = weapon->getParam()->getRes().mGParamList;
                const auto* weapon_common =
                    gparam->get<ksys::res::GParamListObjType::WeaponCommon>();
                if (ksys::act::hasOneTagAtLeast(target_accessor,
                                                weapon_common->mThroughActor.ref()))
                    continue;

                ksys::act::ActorLinkConstDataAccess parent_accessor;
                if (ksys::act::acquireActor(&weapon->mParentLink, &parent_accessor) &&
                    ksys::act::acc::isActorFlag2Bit6Set(parent_accessor))
                    continue;
            }

            if (hasNoDamageReactionForAttack(target_accessor, attack_sensor->mAttackType,
                                             attack_sensor->mAttackAttr))
                continue;
            if (isAttackBlockedByObstacle(point->body_a, point->body_b, attack_sensor,
                                          target_sensor, &attack_sensor->mAttackType))
                continue;
            if (refreshHitHistory16Entry(&mHitHistory16, target_sensor,
                                         attack_sensor->mAtkBodyAddCount))
                continue;

            if (mNumAttackInfos >= 8) {
                updateHitHistory16Timers(&mHitHistory16);
                return;
            }

            sead::Vector3f direction = point->separating_normal;
            if (attack_sensor->mDirType == 4) {
                direction = -point->body_a->getLinearVelocity();
                direction.normalize();
            }

            const sead::Vector3f position =
                it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

            bool blocked_by_filter = false;
            for (sead::ListNode* node = target_sensor->mHitFilters.first();
                 node != target_sensor->mHitFilters.endNode(); node = node->next()) {
                auto* filter = static_cast<TgtHitFilter*>(node);
                if (filter->mCallback->invoke(position, direction, point->material_mask_a,
                                              point->material_mask_b, point->body_a, point->body_b,
                                              attack_sensor, target_sensor)) {
                    blocked_by_filter = true;
                    break;
                }
            }
            if (blocked_by_filter)
                continue;

            AttackInfo& attack_info = attackInfoAt(mNumAttackInfos);
            attack_info.initHitWithGuard(
                it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB),
                -point->separating_normal, point->material_mask_b, point->material_mask_a,
                target_sensor, attack_sensor);
            attack_info.mContactLayer = point->body_b->getContactLayer();
            attack_info.mBodyName = point->body_b->getHkBodyName();

            ksys::act::ActorLinkConstDataAccess link_accessor;
            target_sensor->acquireActor(&link_accessor);
            link_accessor.linkAcquireImmediately(&attack_info.mProcLink);

            ++mNumAttackInfos;
            addHitHistory16Entry(&mHitHistory16, target_sensor, attack_sensor->mAtkBodyAddCount);
        }
    }

    updateHitHistory16Timers(&mHitHistory16);
}

namespace {

/// Returned by the getters when no attack information has been collected.
AttackInfo sDummyAttackInfo;
SensorAttackInfo sDummySensorAttackInfo;

}  // namespace

s32 ActorAtk::getNumAttackInfo() const {
    if (!mAttackHitList)
        return 0;
    return mAttackHitList->mNumAttackInfos;
}

s32 ActorAtk::getNumSensorAttackInfo() const {
    if (!mSensorAttackInfoArray)
        return 0;
    return mSensorAttackInfoArray->mNumSensorAttackInfos;
}

// NON_MATCHING: the dummy attack info static lives at a different address, so the original forms
// its address as a base plus an offset while this build references the standalone symbol; the
// instructions and the size are the same.
AttackInfo* ActorAtk::getAttackInfo(s32 index) const {
    if (!mAttackHitList)
        return &sDummyAttackInfo;

    const s32 num = mAttackHitList->mNumAttackInfos;
    AttackInfo* info = &mAttackHitList->attackInfoAt(index);
    if (num <= index)
        info = &sDummyAttackInfo;
    return info;
}

SensorAttackInfo* ActorAtk::getSensorAttackInfo(s32 index) const {
    if (!mSensorAttackInfoArray)
        return &sDummySensorAttackInfo;

    if (mSensorAttackInfoArray->mNumSensorAttackInfos <= index)
        return &sDummySensorAttackInfo;

    SensorAttackInfoList* infos = mSensorAttackInfoArray;
    if (u32(index) < 8)
        return &infos->mAttackInfos[index];
    return &infos->mAttackInfos[0];
}

bool ActorAtk::hasAttackInfo() const {
    if (!mAttackHitList)
        return false;
    return mAttackHitList->mNumAttackInfos > 0;
}

bool ActorAtk::hasSensorAttackInfo() const {
    if (!mSensorAttackInfoArray)
        return false;
    return mSensorAttackInfoArray->mNumSensorAttackInfos > 0;
}

void ActorAtk::free() {
    mAttackContactInfos.freeBuffer();
    mAttackCollisionInfos.freeBuffer();
    mTgtContactInfos.freeBuffer();
    mTgtCollisionInfos.freeBuffer();

    if (mAttackHitList) {
        delete mAttackHitList;
        mAttackHitList = nullptr;
    }

    SensorAttackInfoList* sensor_infos = mSensorAttackInfoArray;
    if (sensor_infos) {
        destroySensorAttackInfoArray(sensor_infos);
        operator delete(sensor_infos);
        mSensorAttackInfoArray = nullptr;
    }

    if (mAtkSensor) {
        delete mAtkSensor;
        mAtkSensor = nullptr;
    }

    if (mTgtSensor) {
        delete mTgtSensor;
        mTgtSensor = nullptr;
    }
}

}  // namespace uking::act
