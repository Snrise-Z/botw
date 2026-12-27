#include "Game/Actor/actWolfLink.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiIsAliveEnemyOrWolfOrBearActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actClothReactionUnit.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actWolfLinkMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCureItem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"
#include "KingSystem/System/StatisticsMgr.h"

namespace uking::act {

void* WolfLink::SetTargetMessageSender::getUserData() {
    return nullptr;
}

void* WolfLink::ClearTargetMessageSender::getUserData() {
    return nullptr;
}

bool WolfLink::SensorAttackPlayerFilter::invoke(
    const sead::Vector3f& position, const sead::Vector3f& direction,
    const ksys::phys::MaterialMask& material_mask_a,
    const ksys::phys::MaterialMask& material_mask_b, ksys::phys::RigidBody* body_a,
    ksys::phys::RigidBody* body_b, AtkSensor* attack_sensor, TgtSensor* target_sensor) {
    return body_a->getContactLayer() == ksys::phys::ContactLayer::SensorAttackPlayer;
}

WolfLink::WolfLink(const CreateArg& arg)
    : Enemy(arg), mRainStopsASKeyState(this), mSetTargetMessageSender(*this),
      mClearTargetMessageSender(*this) {
    mSensorAttackPlayerFilterEntry.mCallback = &mSensorAttackPlayerFilter;
}

WolfLink::~WolfLink() = default;

// NON_MATCHING: the inlined constructor initialises the same fields to the same values; our
// compiler additionally zero-initialises the RainStops timers through ksys::Timer's default
// constructor and schedules the remaining stores differently (the hit filter callback store ends up
// at the end instead of near the filter it belongs to).
WolfLink* WolfLink::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) WolfLink(arg);
}

bool WolfLink::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    if (!Enemy::prepareInit_(heap, arg))
        return false;

    mRestrictedTargets.tryAllocBuffer(16, heap, 8);
    return true;
}

void WolfLink::onPreDeleteStart_(PrepareArg& arg) {
    Enemy::onPreDeleteStart_(arg);
}

void WolfLink::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    Enemy::preDelete2_(arg);
    mRestrictedTargets.freeBuffer();
}

bool WolfLink::shouldUnload(u32* out_reason) {
    u32 reason = 0;
    const bool should_unload = Enemy::shouldUnload(&reason);
    if (should_unload)
        uking::ui::showInfoOverlay(0x28);

    *out_reason = reason;
    return should_unload;
}

bool WolfLink::startPreparingForPreDelete_() {
    if (!Enemy::startPreparingForPreDelete_())
        return false;

    if (getTargetInfo().mTargetLink.hasProc()) {
        mClearTargetMessageSender.sendMessageToProcLink(&getTargetInfo().mTargetLink, false);
        getTargetInfo().mTargetLink.reset();
        getTargetInfo().mState = 0;
    }

    if (auto* mgr = WolfLinkMgr::instance())
        mgr->saveAndUnregisterWolfLink(this, true);

    return true;
}

void WolfLink::clearTarget() {
    if (!getTargetInfo().mTargetLink.hasProc())
        return;

    mClearTargetMessageSender.sendMessageToProcLink(&getTargetInfo().mTargetLink, false);
    getTargetInfo().mTargetLink.reset();
    getTargetInfo().mState = 0;
}

bool WolfLink::handleActorMessage(const ksys::Message* message) {
    static constexpr u32 cSetMtxMessage = 0x080000a7;
    static constexpr u32 cHideMessage = 0x03000010;

    if (Enemy::handleActorMessage(message))
        return true;

    if (message->getType().value == cSetMtxMessage) {
        if (auto* mtx = static_cast<const sead::Matrix34f*>(message->getUserData())) {
            setMtx(*mtx, true, true);
            onMtxUpdated();
        }
        return true;
    }

    if (message->getType().value == cHideMessage) {
        getActorFlags2().set(ActorFlag2::Invisible);
        return true;
    }

    return false;
}

void WolfLink::initLife() {
    const s32 life = mLife;
    if (life >= 0) {
        if (s32* dst = getLife())
            *dst = life;
        mLife = -1;
    } else {
        DynamicActor::initLife();
    }
}

void WolfLink::startInvincible(bool is_start, bool start_timer) {
    if (mFlags.isOnBit(2))
        return;

    if (start_timer) {
        // Materialised so that the bounded timer access is emitted, as in the original.
        volatile s32 index = 8;
        setTimerRate(index, -1.0f);
    }

    getDamageMgr()->mDisableDamageCalc = 1;
    mFlags.setBit(2);
}

void WolfLink::endInvincible() {
    if (!mFlags.isOnBit(2))
        return;

    // Materialised so that the bounded timer access is emitted, as in the original.
    volatile s32 index = 8;
    setTimerRate(index, 0.0f);
    resetTimer(8);
    getDamageMgr()->mDisableDamageCalc = 0;
    mFlags.resetBit(2);
}

s32 compareWolfLinkRestrictedTargetActorId(const WolfLink::RestrictedTarget* a,
                                           const WolfLink::RestrictedTarget* b) {
    if (a->mActorId < b->mActorId)
        return -1;
    return b->mActorId < a->mActorId;
}

// NON_MATCHING: identical target lookup and insertion; our compiler turns the time-selection
// switch into bit tests instead of the original's jump table and materialises the binary-search
// equality test differently.
void WolfLink::addRestrictedTarget(ksys::act::BaseProcLink* link, s32 type) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return;

    f32 time = 0.0f;
    switch (type) {
    case 0:
    case 2:
        time = mWolfLinkParam->mRestrictedTargetTimeNormal.ref();
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        time = 90.0f;
        break;
    case 4:
    case 6:
        time = mWolfLinkParam->mRestrictedTargetTimeSpecial.ref();
        break;
    default:
        break;
    }

    const u32 actor_id = accessor.getId();
    if (findRestrictedTargetIndex(actor_id) != -1)
        return;

    const s32 index = sead::Mathi::min(mNumRestrictedTargets, 15);
    if (mRestrictedTargets.size() <= index)
        return;

    RestrictedTarget& target = mRestrictedTargets[index];
    if (target.mActorId != u32(-1))
        return;

    target.mTimer.reset(time, -1.0f);
    target.mActorId = actor_id;
    target.mType = type;
    target.mLink = *link;
    target.mFlag = 1;

    mNumRestrictedTargets = sead::Mathi::clamp(mNumRestrictedTargets + 1, 0, 15);
    mRestrictedTargets.heapSort(compareWolfLinkRestrictedTargetActorId, 0,
                                sead::Mathi::min(mNumRestrictedTargets, 15));
}

// NON_MATCHING: identical binary search over the restricted targets; our compiler materialises the
// equality test with a direct branch instead of the original's two comparison results.
bool WolfLink::isCurrentTargetRestricted() {
    ksys::act::BaseProcLink* link = &getTargetInfo().mTargetLink;
    if (!link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return false;

    return findRestrictedTargetIndex(accessor.getId()) != -1;
}

// NON_MATCHING: identical binary search over the restricted targets; our compiler materialises the
// equality test with a direct branch instead of the original's two comparison results.
u32 WolfLink::getRestrictedTargetType(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(link, &accessor))
        return 0;

    const s32 index = findRestrictedTargetIndex(accessor.getId());
    if (index == -1)
        return 0;

    return mRestrictedTargets[index].mType;
}

// NON_MATCHING: identical forward to getRestrictedTargetType; the zero-extension of the returned
// value is encoded as a 32-bit move instead of an AND with the 32-bit mask.
u64 WolfLink::getCurrentTargetRestrictedType() {
    return getRestrictedTargetType(&getTargetInfo().mTargetLink);
}

s32 WolfLink::getDefensePower() {
    const f32 base = mWolfLinkParam->mDefenseBase.ref();
    const f32 heart_mod = mWolfLinkParam->mDefenseHeartMod.ref();
    const s32 hearts = getMaxHp() / 4;
    return static_cast<s32>(base + heart_mod * hearts);
}

s32 WolfLink::getBaseAtkPower() {
    const f32 base = mWolfLinkParam->mAttackBase.ref();
    const f32 heart_mod = mWolfLinkParam->mAttackHeartMod.ref();
    const bool powered_up = mFlags.isOnBit(12);
    const s32 hearts = getMaxHp() / 4;

    s32 power = static_cast<s32>(base + heart_mod * hearts);
    if (powered_up)
        power *= mWolfLinkParam->mPowerUpFoodAttackMod.ref();

    return power;
}

// NON_MATCHING: identical switch, timer fields and random calculation; our compiler keeps the field
// pointers of the look-at cases live instead of reloading them and uses a different register for
// the random constant.
void WolfLink::resetTimer(s32 index) {
    if (!getParam() || !getParam()->getRes().mGParamList)
        return;

    f32 min = 0.0f;
    f32 rand_range = 0.0f;
    switch (index) {
    case 0:
        min = mWolfLinkParam->mHowlCooldownCounterLength.ref();
        rand_range = mWolfLinkParam->mHowlCooldownCounterRand.ref();
        break;
    case 1:
        min = mWolfLinkParam->mHealCooldownCounterLength.ref();
        rand_range = mWolfLinkParam->mHealCooldownCounterRand.ref();
        break;
    case 2:
        min = mWolfLinkParam->mFailPathCooldownCounterLength.ref();
        rand_range = mWolfLinkParam->mFailPathCooldownCounterRand.ref();
        break;
    case 3:
        if (!mASList)
            return;
        if (mASList->getCurrentASName(0, 0) == "Wait") {
            min = mWolfLinkParam->mLookAtCooldownWait.ref();
            rand_range = mWolfLinkParam->mLookAtCooldownWaitRand.ref();
        } else {
            min = mWolfLinkParam->mLookAtCooldownRun.ref();
            rand_range = mWolfLinkParam->mLookAtCooldownRunRand.ref();
        }
        break;
    case 4:
        if (!mASList)
            return;
        if (mASList->getCurrentASName(0, 0) == "Wait") {
            min = mWolfLinkParam->mLookAtCounterWait.ref();
            rand_range = mWolfLinkParam->mLookAtCounterWaitRand.ref();
        } else {
            min = mWolfLinkParam->mLookAtCounterRun.ref();
            rand_range = mWolfLinkParam->mLookAtCounterRunRand.ref();
        }
        break;
    case 5:
        min = mWolfLinkParam->mRetargetCooldownCounterLength.ref();
        rand_range = mWolfLinkParam->mRetargetCooldownCounterRand.ref();
        break;
    case 6:
        min = mWolfLinkParam->mAfterTargetDeathCounterRand.ref();
        rand_range = min;
        break;
    case 7:
        min = mWolfLinkParam->mLostTargetCounterLength.ref();
        rand_range = mWolfLinkParam->mLostTargetCounterRand.ref();
        break;
    case 8:
        min = mWolfLinkParam->mInvinceableCounterLength.ref();
        rand_range = mWolfLinkParam->mInvinceableCounterRand.ref();
        break;
    case 9:
        min = 30.0f;
        break;
    case 10:
        min = mWolfLinkParam->mSafePosFailCounter.ref();
        break;
    case 11:
    case 12:
        break;
    case 13:
        min = mWolfLinkParam->mGiveUpShiekSensorLength.ref();
        break;
    case 14:
        min = mWolfLinkParam->mRetryShiekSensorLength.ref();
        break;
    case 15:
        min = mWolfLinkParam->mBattleWallHitLength.ref();
        break;
    case 16:
        min = mWolfLinkParam->mFollowRetryLength.ref();
        break;
    case 17:
        min = mWolfLinkParam->mPowerUpFoodLength.ref();
        break;
    case 18:
        min = 300.0f;
        break;
    default:
        break;
    }

    const f32 max = min + rand_range;
    const f32 value = min + (max - min) * sead::GlobalRandom::instance()->getF32();
    mTimers[index].value = value;
    mTimers[index].previous_value = value;
}

sead::Vector3f WolfLink::getTargetSurfacePoint() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&getTargetInfo().mTargetLink, &accessor))
        return getTargetInfo().mPosition;

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const sead::BoundBox3f& aabb = accessor.getAabb();

    sead::Vector3f out;
    const sead::Vector3f wolf_pos = getMtx().getTranslation();
    calcEllipsoidPointTowardsPos(&out, mtx, aabb, wolf_pos);
    return out;
}

// NON_MATCHING: register allocation and a few equivalent expression forms differ (the bounded
// indexing of mTimers is folded differently and the sensor index clamp is expressed with the
// opposite condition); the branches and the algorithm are identical.
bool WolfLink::searchWolfLinkTarget(f32 search_range, s32 sensor_type, s32 search_type,
                                    s32 priority) {
    const auto* wolf_param = getParam()->getRes().mGParamList->getWolfLink();
    if (!wolf_param)
        return false;

    if (getTargetInfo().mTargetLink.hasProc() && search_type == mSearchType &&
        mTimers[5].value > sead::Mathf::epsilon()) {
        return true;
    }

    auto* awareness = mAwareness;
    if (!awareness)
        return false;

    s32 sensor_index = sensor_type;
    if (sensor_index == 0x539)
        sensor_index = 0;
    if (u32(sensor_index) >= 4)
        sensor_index = 0;

    auto* sensor = awareness->getSensor(sensor_index);
    if (!sensor)
        return false;

    const s32 num_sources = sensor->getSourcePool().getNumSources();
    if (num_sources == 0)
        return false;

    const f32 search_range_sq = search_range * search_range;
    const sead::Vector3f wolf_pos = mMtx.getTranslation();
    const bool filtered = sensor_type == 0x539;

    uking::ai::IsAliveEnemyOrWolfOrBearActorFilter filter;

    ksys::act::AwarenessSource* best_source = nullptr;
    bool best_is_restricted = false;

    for (s32 i = 0; i < num_sources; ++i) {
        ksys::act::AwarenessSource* source;
        if (filtered) {
            source = sensor->getSourcePool().getNextSource(&filter);
            if (!source)
                break;
        } else {
            source = sensor->getSourcePool().getSource(i);
            if (!source)
                continue;
        }

        ksys::act::BaseProcLink* link = &source->getTargetLink();
        if (!link->hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(link, &accessor) || accessor.hasTag(0x7993f871))
            continue;

        const sead::Matrix34f& target_mtx = accessor.getActorMtx();
        const sead::Vector3f target_pos = target_mtx.getTranslation();
        const sead::Vector3f& player_pos = getPlayerPosition();

        const f32 wolf_dx = wolf_pos.x - target_pos.x;
        const f32 wolf_dz = wolf_pos.z - target_pos.z;
        if (search_range_sq < wolf_dx * wolf_dx + wolf_dz * wolf_dz)
            break;

        const f32 player_dx = player_pos.x - target_pos.x;
        const f32 player_dz = player_pos.z - target_pos.z;
        if (search_range_sq < player_dx * player_dx + player_dz * player_dz)
            continue;

        if (sead::Mathf::abs(wolf_pos.y - target_pos.y) > 6.0f)
            continue;

        const u32 actor_id = accessor.getId();
        bool is_restricted = false;
        bool type_allowed = false;
        const s32 restricted_index = findRestrictedTargetIndex(actor_id);
        if (restricted_index != -1) {
            is_restricted = true;
            if (const auto* target = mRestrictedTargets.get(restricted_index)) {
                const u32 type = target->mType;
                if (type <= 7)
                    type_allowed = (0x94 >> type) & 1;
            }
        }

        if ((!best_is_restricted && best_source) || (is_restricted && !type_allowed))
            continue;

        bool accepted = false;
        switch (search_type) {
        case 1: {
            const bool is_lod_far = ksys::act::isActorLodFar(accessor);
            bool can_target = !is_lod_far;

            if (accessor.hasTag(0xa4c7ba34)) {
                if (is_lod_far)
                    break;
            } else {
                const sead::SafeString& profile = accessor.getProfile();
                if (profile == "GiantEnemy" || profile == "LastBoss") {
                    if (is_lod_far)
                        break;
                } else if (profile == "SiteBoss") {
                    if (is_lod_far)
                        break;
                } else {
                    if (getEnemyStateForTargetMaybe(accessor) == 1)
                        break;
                    can_target = true;
                }
            }

            if (auto* rideable = ksys::act::acc::getHorseOptions(accessor)) {
                if ((rideable->getProcLink().mRideState & 0xff) == 1 ||
                    rideable->getProcLink().mAppliedRideState == 1) {
                    can_target = false;
                }
            }

            sead::Vector3f nav_mesh_pos;
            if (!isNavMeshFaceTraversableAtPos(3.0f, 0, getNavMeshCharacter(), &nav_mesh_pos)) {
                if (accessor.getName().findIndex("_Guard_") != -1) {
                    addRestrictedTarget(link, 7);
                    is_restricted = true;
                } else {
                    addRestrictedTarget(link, 5);
                    break;
                }
            }

            if (!can_target)
                break;
            accepted = true;
            break;
        }
        case 2: {
            if (!accessor.hasTag(0xf535e420) || !accessor.hasTag(0x14185415))
                break;

            const auto* cure_item = accessor.getGParamList()->getCureItem();
            if (!cure_item || cure_item->mHitPointRecover.ref() <= 0)
                break;

            bool alive = true;
            if (accessor.getProfile() == "CapturedActor") {
                if (!accessor.hasTag(0x66f76965))
                    alive = accessor.actorGetLife() < 1;
            }

            if (!alive)
                break;

            if (!isBgGroundHitFromAccess(accessor)) {
                const sead::Matrix34f& mtx = accessor.getActorMtx();
                const sead::Vector3f pos = mtx.getTranslation();

                sead::Vector3f aabb_a;
                sead::Vector3f aabb_b;
                ksys::act::acc::getAabb(accessor, &aabb_a, &aabb_b);

                const f32 offset = 2.0f * (aabb_b.y - aabb_a.y);
                const sead::Vector3f ellipsoid_pos = pos - offset * sead::Vector3f::ey;

                sead::Vector3f ground_pos;
                calcEllipsoidPointTowardsPos(&ground_pos, mtx, sead::BoundBox3f(aabb_a, aabb_b),
                                             ellipsoid_pos);
                if (!hasNavMeshGroundBelowPos(ground_pos, wolf_param->mMaxHeightHealable.ref()))
                    break;
            }

            accepted = true;
            break;
        }
        case 3: {
            if (ksys::act::isActorLodFar(accessor))
                break;

            if (!ksys::act::isPreyOrSwarm(link) || ksys::act::isWolfOrBear(link) ||
                !ksys::act::actorIsAlive(link))
                break;

            if (accessor.hasTag(0x5ad0d068) || accessor.hasTag(0x294c7640) ||
                accessor.hasTag(0xfa5c683e))
                break;

            bool can_target = true;
            if (auto* rideable = ksys::act::acc::getHorseOptions(accessor)) {
                if ((rideable->getProcLink().mRideState & 0xff) == 1 ||
                    rideable->getProcLink().mAppliedRideState == 1) {
                    can_target = false;
                }
            }

            sead::Vector3f nav_mesh_pos;
            if (!isNavMeshFaceTraversableAtPos(3.0f, 0, getNavMeshCharacter(), &nav_mesh_pos)) {
                addRestrictedTarget(link, 5);
                break;
            }

            if (!can_target)
                break;
            accepted = true;
            break;
        }
        case 4: {
            if (ksys::act::isActorLodFar(accessor))
                break;
            if (accessor.getName().findIndex("Animal") == -1)
                break;
            accepted = true;
            break;
        }
        default:
            break;
        }

        if (!accepted)
            continue;

        bool select = false;
        bool stop = false;
        if (!best_source || (best_is_restricted && !is_restricted)) {
            select = true;
        } else {
            switch (priority) {
            case 0:
                select = true;
                stop = true;
                break;
            case 1:
                select = source->getTerrorLevel() > best_source->getTerrorLevel();
                break;
            case 2:
                select = source->getTerrorLevel() < best_source->getTerrorLevel();
                break;
            case 3:
                select = source->getDistance() < best_source->getDistance();
                break;
            case 4:
                select = source->getDistance() > best_source->getDistance();
                break;
            default:
                break;
            }
        }

        if (select) {
            ksys::act::ActorLinkConstDataAccess check_accessor;
            if (ksys::act::acquireActor(link, &check_accessor)) {
                best_is_restricted = findRestrictedTargetIndex(check_accessor.getId()) != -1;
            }
            best_source = source;
        }

        if (stop)
            break;
    }

    if (!best_source)
        return false;

    ksys::act::BaseProcLink* best_link = &best_source->getTargetLink();
    if (!best_link->hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess best_accessor;
    if (!ksys::act::acquireActor(best_link, &best_accessor))
        return false;

    resetTimer(5);

    ksys::act::BaseProcLink* previous_target = &getTargetInfo().mTargetLink;
    bool send_messages = true;
    if (previous_target->hasProc()) {
        if (best_link->operator==(*previous_target)) {
            send_messages = false;
        } else if ((search_type | 2) == 3) {
            mClearTargetMessageSender.sendMessageToProcLink(previous_target, false);
        }
    }

    if (send_messages) {
        if ((search_type | 2) == 3)
            mSetTargetMessageSender.sendMessageToAccessor(best_accessor, false);
        const sead::Matrix34f* mtx = &best_accessor.getActorMtx();
        const sead::Vector3f* pos = ksys::act::acc::getPosition2(best_accessor);
        setTargetInfoMaybe(&getTargetInfo(), best_link, mtx, pos);
    }

    mSearchType = search_type;
    return true;
}

s32 WolfLink::getMaxHp() {
    return mMaxLife;
}

// NON_MATCHING: the timer loop is strength-reduced (pointer increment instead of the original's
// indexed access with a range clamp) and the register allocation differs; the arithmetic and the
// calls are identical.
void WolfLink::preCalc() {
    Enemy::preCalc();

    if (mClothReactionUnit) {
        if (auto* bg_ground = mClothReactionUnit->mBgGround) {
            auto* controller = getCharacterController();
            if (controller && controller->isOnGround()) {
                if (!bg_ground->mIsActive)
                    bg_ground->activate();
            } else {
                if (bg_ground->mIsActive)
                    bg_ground->deactivate();
            }
        }
    }

    const f32 time_scale = mLodState ? mLodState->getTimeScale() : 0.0f;
    for (s32 i = 0; i != 19; ++i) {
        if (mTimers[i].value > sead::Mathf::epsilon()) {
            mTimers[i].value = mTimers[i].value + time_scale * mTimers[i].rate;
            mTimers[i].update();
        }
    }

    updateRestrictedTargets();
    updateInvincibleAndPowerUpTimers();

    if (auto* controller = getCharacterController()) {
        const f32 speed = controller->getSpeed() / 11.0f;
        uking::ai::emitNoise(speed + speed, this, true, false);
    }

    updateSafeRestartPos();

    if (auto* nav_mesh = getNavMeshCharacter()) {
        if (auto* controller = getCharacterController()) {
            const f32 speed = controller->getSpeed() / 11.0f * 1.25f;
            nav_mesh->setGoalDir(sead::Vector3f(0.0f, 0.0f, speed));
        }
    }

    updateTargetReachableFlag();
    updateTackleAttackMaybe();
}

// NON_MATCHING: the compiler strength-reduces the target loop (reloading the array data and size
// and re-clamping the index on every iteration) and merges the two adjacent timer stores into one
// wide store; the control flow and the operations are identical.
void WolfLink::updateRestrictedTargets() {
    const s32 num_targets = mRestrictedTargets.size();
    if (num_targets == 0)
        return;

    s32 num_removed = 0;
    for (s32 i = 0; i != num_targets; ++i) {
        RestrictedTarget& target = mRestrictedTargets[i];
        if (!target.mFlag)
            break;

        ksys::act::ActorLinkConstDataAccess accessor;
        bool remove = false;
        if (!target.mLink.hasProc() || !ksys::act::acquireActor(&target.mLink, &accessor)) {
            remove = true;
        } else {
            switch (target.mType) {
            case 1:
            case 3:
                target.mTimer.update();
                if (target.mTimer.value <= sead::Mathf::epsilon()) {
                    if (!accessor.getNavMeshCharacter() && accessor.getProfile() == "Guardian") {
                        remove = true;
                    } else {
                        const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
                        if (checkNavMeshLineOfSightForCharacterMaybe(nullptr, getNavMeshCharacter(),
                                                                     pos, 10.0f)) {
                            remove = true;
                        } else {
                            target.mTimer.value = 90.0f;
                            target.mTimer.previous_value = 90.0f;
                        }
                    }
                }
                break;
            case 5:
            case 7:
                target.mTimer.update();
                if (target.mTimer.value <= sead::Mathf::epsilon()) {
                    sead::Vector3f pos = accessor.getActorMtx().getTranslation();
                    if (isNavMeshFaceTraversableAtPos(3.0f, 0, getNavMeshCharacter(), &pos)) {
                        remove = true;
                    } else {
                        target.mTimer.value = 90.0f;
                        target.mTimer.previous_value = 90.0f;
                    }
                }
                break;
            default:
                target.mTimer.update();
                if (target.mTimer.value <= sead::Mathf::epsilon())
                    remove = true;
                break;
            }
        }

        if (remove) {
            target.mFlag = 0;
            target.mTimer.rate = -1.0f;
            target.mType = 0;
            target.mActorId = -1;
            target.mLink.reset();
            ++num_removed;
        }
    }

    if (num_removed >= 1) {
        mRestrictedTargets.heapSort(compareWolfLinkRestrictedTargetActorId, 0,
                                    sead::Mathi::min(mNumRestrictedTargets, 15));
        mNumRestrictedTargets = sead::Mathi::clamp(mNumRestrictedTargets - num_removed, 0, 15);
    }
}

// NON_MATCHING: the four-iteration sequence loop is not unrolled, so the four name comparisons
// are emitted as a loop instead of an unrolled chain and the frame is smaller; the logic is
// identical.
void WolfLink::updateInvincibleAndPowerUpTimers() {
    if (!mASList)
        return;

    if (mTimers[8].value <= sead::Mathf::epsilon()) {
        getDamageMgr()->mDisableDamageCalc = 0;
        mFlags.resetBit(2);
        resetTimer(8);
        volatile s32 index = 8;
        setTimerRate(index, 0.0f);
    }

    if (mTimers[17].value <= sead::Mathf::epsilon()) {
        mFlags.resetBit(12);
        volatile s32 index = 17;
        setTimerRate(index, 0.0f);
    }

    mASList->setObjectStateFlag(0x42, 0x12, getInWater(), 1);
    updateRainStopsASKey(&mRainStopsASKeyState);

    if (ksys::act::attentionStuff(this))
        mFlags.setBit(4);
    else
        mFlags.resetBit(4);

    s32 num_matched = 0;
    bool invoked = false;
    for (s32 i = 0; i != 4; ++i) {
        if (mASList->getCurrentASName(0, i) == "Move_Attack") {
            if (num_matched != 0)
                return;
            ++num_matched;
        }
        invoked |= mASList->invokeSequenceFunction(0, i, &ksys::as::Sequence::isPlaying);
    }

    if (invoked && num_matched < 2) {
        resetTimer(3);
        volatile s32 index = 4;
        ksys::Timer& timer = mTimers[index];
        timer.value = 0.0f;
        timer.previous_value = 0.0f;
    }
}

// NON_MATCHING: only stack slot selection and register allocation differ, and the position copy is
// split into individual member copies instead of the original's wide copy; the logic is identical.
void WolfLink::updateSafeRestartPos() {
    volatile s32 index = 9;
    if (mTimers[index].value > sead::Mathf::epsilon())
        return;

    index = 10;
    if (mTimers[index].value > sead::Mathf::epsilon())
        return;

    const sead::Vector3f pos = mMtx.getTranslation();

    auto* stats_mgr = ksys::StatisticsMgr::instance();
    if (stats_mgr->isGridReady()) {
        u32 mask;
        if (stats_mgr->queryImpl(reinterpret_cast<f32*>(&mask), 1, mPlayerSafetyStats, &pos)) {
            f32 x = 0.0f;
            if (sead::Mathf::abs(pos.x) > 1.1920929e-06f)
                x = pos.x / 5.0f;

            f32 z = 0.0f;
            if (sead::Mathf::abs(pos.z) > 1.1920929e-06f)
                z = pos.z / 5.0f;

            const u32 cell_x =
                static_cast<u32>((x - static_cast<f32>(sead::Mathf::floor(x))) * 5.0f);
            const u32 cell_z =
                static_cast<u32>((z - static_cast<f32>(sead::Mathf::floor(z))) * 5.0f);

            if ((mask & (1u << (cell_z * 5 + cell_x))) == 0)
                return;
        }
    }

    if (!getParam()->getRes().mGParamList->getWolfLink())
        return;
    if (getInWater())
        return;

    if (!getCharacterController())
        return;
    if (!getCharacterController()->isOnGround())
        return;

    resetTimer(9);
    mRespawnPos = mHomePos;
    mHomePos = pos;
}

void WolfLink::updateTargetReachableFlag() {
    if (!getTargetInfo().mTargetLink.hasProc()) {
        mFlags.resetBit(13);
        return;
    }

    const sead::Vector3f pos = getTargetSurfacePoint();
    if (pos.isNan()) {
        mFlags.resetBit(13);
        return;
    }

    if (checkNavMeshLineOfSightForCharacterMaybe(nullptr, getNavMeshCharacter(), pos, 10.0f))
        mFlags.setBit(13);
    else
        mFlags.resetBit(13);
}

// NON_MATCHING: the flag bit tests are lowered with a mask and compare instead of the original's
// direct bit tests, and register allocation differs; the control flow is identical.
void WolfLink::updateTackleAttackMaybe() {
    if (!mASList)
        return;

    ksys::as::ASEvent event;
    const bool playing = mASList->invokeSequenceCallbackOnAnySequence(
        3, &event, &ksys::as::getASEventForFourthSlot, 0, 1);

    if (!mFlags.isOnBit(0)) {
        if (!mFlags.isOnBit(1) && !playing)
            startTackleAttackMaybe();
    } else if (!mFlags.isOnBit(1)) {
        if (!playing || hasAttackInfo(this)) {
            if (playing)
                mFlags.setBit(1);

            if (auto* body_group = getPhysics()->findBodyGroupByName(getStr_Atk())) {
                if (auto* body = body_group->findBodyByHavokName("AtkBody")) {
                    setBodyContactLayerSensorNoHit(body, nullptr);
                    if (auto* controller = getCharacterController()) {
                        controller->setColImpulseScale(1.0f);
                        mFlags.resetBit(0);
                    }
                }
            }
        }
    }

    if (mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying) ||
        mASList->isASFinished(0, 0))
        mFlags.resetBit(1);
}

// NON_MATCHING: the getBaseAtkPower call goes through a vtable slot three entries earlier than the
// original (the base-class virtual ordering is not fully modelled yet), the rigid-body name
// temporary is built on the stack instead of referencing a shared static, and register allocation
// differs; the logic is identical.
void WolfLink::startTackleAttackMaybe() {
    auto* body_group = getPhysics()->findBodyGroupByName(getStr_Atk());
    if (!body_group)
        return;

    auto* attack_body = body_group->findBodyByHavokName("AtkBody");
    if (!attack_body)
        return;

    const auto* attack = getParam()->getRes().mGParamList->getAttack();
    const s32 attack_power = attack->mImpulse.ref();

    ksys::act::ActorLinkConstDataAccess accessor;
    u32 attack_attr = 1;
    if (ksys::act::acquireActor(&getTargetInfo().mTargetLink, &accessor)) {
        if (mFlags.isOnBit(9) && accessor.getProfile() == "Enemy") {
            attack_attr = 0x100;
        } else if (accessor.hasTag(0xa4c7ba34) && !accessor.hasTag(0x35b5afc9)) {
            const s32 chance = sead::Mathi::max(
                mWolfLinkParam->mVSStalfosCritChance.ref() - mVSStalfosCritCounter, 0);
            const u64 roll = static_cast<u64>(static_cast<u32>(chance)) *
                             sead::GlobalRandom::instance()->getU32();
            if ((roll & 0x7fffffff00000000ull) == 0) {
                mVSStalfosCritCounter = 0;
                attack_attr = 2;
            } else {
                ++mVSStalfosCritCounter;
            }
        }
    }

    auto* sensor = getActorAttackSensor(this);
    sensor->setAttackParams(0.0f, 0x2000, attack_attr, getBaseAtkPower(), attack_power, 0,
                            attack->mGuardBreakPower.ref(), -1, false, 1, -1);

    if (!attack_body->isAddedToWorld()) {
        attack_body->setTransform(getMtx());
        addAttackRigidBodyToWorld(attack_body, nullptr);
    }

    if (auto* controller = getCharacterController()) {
        controller->setColImpulseScale(0.2f);
        resetAttackRigidBodyContactLayer(attack_body, this, nullptr);
        mFlags.setBit(0);
    }
}

}  // namespace uking::act

namespace sead {
// The comparator-based heap sort is emitted out of line in the original. This instantiation is kept
// out of line so that the call from addRestrictedTarget uses the same instantiation as the
// original.
template __attribute__((noinline)) void
Buffer<uking::act::WolfLink::RestrictedTarget>::heapSort<int (&)(
    const uking::act::WolfLink::RestrictedTarget*, const uking::act::WolfLink::RestrictedTarget*)>(
    int (&)(const uking::act::WolfLink::RestrictedTarget*,
            const uking::act::WolfLink::RestrictedTarget*),
    s32, s32);
}  // namespace sead
