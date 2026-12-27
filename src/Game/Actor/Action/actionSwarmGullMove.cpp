#include "Game/Actor/Action/actionSwarmGullMove.h"

#include <random/seadGlobalRandom.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2Locator.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actSwarmDamageStatus.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmBodyLink.h"
#include "Game/Actor/actSwarmUnitBird.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "aal/Listener.h"
#include "aal/ListenerMgr.h"
#include "aal/SystemAccessor.h"

namespace uking::action {

namespace {

f32 getListenerDistance(const sead::Vector3f& pos) {
    if (auto* mgr = aal::SystemAccessor::getListenerMgr()) {
        if (auto* listener = mgr->getListener(0))
            return listener->calcLocalDistance(pos);
    }
    return 0.0f;
}

void setSoundPos(xlink2::HandleSLink& handle, const sead::Vector3f& pos) {
    auto* event = static_cast<xlink2::EventSLink*>(handle.getEvent());
    if (event && event->getCreateId() == u32(handle.getCreateId()))
        event->setPos(pos);
}

void fadeCry(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;
    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(-1);
}

f32 getSoundDeltaTime() {
    const auto* vfr = ksys::VFR::instance();
    return vfr->getIntervalRatio() * vfr->getFrameTime();
}

}  // namespace

// NON_MATCHING: The AS name and zeroed map parameter pointers are stored in a different order.
SwarmGullMove::SwarmGullMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SwarmGullMove::~SwarmGullMove() {
    mFlapSounds.freeBuffer();
}

bool SwarmGullMove::init_(sead::Heap* heap) {
    return mFlapSounds.tryAllocBuffer(3, heap);
}

inline f32 SwarmGullMove::getCryInterval() const {
    const f32 min = mCrySoundIntervalMin_m ? *mCrySoundIntervalMin_m : 3.0f;
    const f32 max = mCrySoundIntervalMax_m ? *mCrySoundIntervalMax_m : 20.0f;
    return max < min ? min : sead::GlobalRandom::instance()->getF32Range(min, max);
}

void SwarmGullMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }

    act::setSwarmASByName(swarm, mASName_s, false, false, 0, 0);
    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        if (auto* bird = sead::DynamicCast<act::SwarmUnitBird>(swarm->mUnits[i])) {
            bird->resetWander();
            bird->mCryTimer = getCryInterval();
        }
    }
    act::setTgIgnoreObstacle(mActor, true);
    mCryCooldown = 0.0f;
}

// NON_MATCHING: The compiler hoists the AS list array address out of the group loop,
// using different registers for the group member and the corresponding unit index.
void SwarmGullMove::calc_() {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    releaseReadyDeadUnitActors();
    handleUnitDamage(swarm);

    act::SwarmUnitBird* closest = nullptr;
    auto cry_pos = sead::Vector3f::zero;
    f32 min_distance = sead::Mathf::maxNumber();
    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        auto* bird = sead::DynamicCast<act::SwarmUnitBird>(swarm->mUnits[i]);
        if (!bird || bird->isReleased())
            continue;

        if (bird->mMode == act::SwarmUnitBird::Mode::Wander)
            bird->updateCircleTarget();
        bird->steerTowardTarget();

        const f32 remaining = bird->mCryTimer - getSoundDeltaTime();
        if (remaining <= 0.0f) {
            sead::Vector3f pos;
            bird->mLocalMtx.getTranslation(pos);
            const f32 distance = getListenerDistance(pos);
            if (distance <= 80.0f && distance < min_distance) {
                closest = bird;
                min_distance = distance;
                cry_pos = pos;
            }
            bird->mCryTimer = getCryInterval();
        } else {
            bird->mCryTimer = remaining;
        }
    }

    // Each animation group produces one event for all birds playing its sequence.
    for (s32 group = 0; group < swarm->mASLists.size(); ++group) {
        auto* list = swarm->mASLists[group];
        if (!list || !list->invokeSequenceCallbackOnAnySequence(
                         0x40, nullptr, &ksys::as::getASEventForFirstSlot, 0, true))
            continue;
        for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
            const s32 index = swarm->getUnitIndexForASList(group, i);
            if (index < 0)
                break;
            auto* unit = swarm->mUnits[index];
            if (unit && !unit->isReleased()) {
                sead::Vector3f pos;
                unit->mLocalMtx.getTranslation(pos);
                insertPosSortedByListenerDistance(pos);
            }
        }
    }
    emitQueuedFlapSounds();

    if (closest) {
        if (mCryCooldown <= 0.0f) {
            ksys::snd::emitSLink(mActor, "Cry", &closest->mCrySound);
            setSoundPos(closest->mCrySound, cry_pos);
        }
        // Even a suppressed cry restarts the quiet interval for the whole flock.
        mCryCooldown = 0.3f;
    }
    if (mCryCooldown > 0.0f) {
        mCryCooldown -= getSoundDeltaTime();
        if (mCryCooldown <= 0.0f)
            mCryCooldown = 0.0f;
    }
}

void SwarmGullMove::releaseReadyDeadUnitActors() {
    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (request.handle.isProcReady()) {
            auto* actor = sead::DynamicCast<act::DynamicActor>(request.handle.getProc());
            auto* bird = request.unit;
            if (!actor || !bird)
                continue;

            auto mtx = bird->mLocalMtx;
            auto pos = mtx.getTranslation();
            f32 height;
            if (act::getTerrainHeight(&height, pos) == 2 && pos.y < height + 0.1f) {
                pos.y = height + 0.1f;
                mtx.setTranslation(pos);
            }
            actor->clearFadeInCreate();
            actor->setMatrix(mtx, nullptr);
            actor->setVelocity(&bird->mVelocity.mean, nullptr);
            act::setSwarmDropTableParam(actor);
            request.handle.releaseAndWakeProc();
            bird->release();
        } else if (request.handle.hasProcCreationFailed()) {
            request.handle.deleteProcIfFailed();
        }
    }
}

inline bool SwarmGullMove::isPendingDrop(const act::SwarmUnitBird* unit) const {
    for (const auto& request : mDropRequests) {
        if (request.unit == unit)
            return true;
    }
    return false;
}

// NON_MATCHING: The element-state getter takes an unused argument, passed as zero here.
// The compiler folds the three slot loads into a single indexed load before clearing the status.
void SwarmGullMove::handleUnitDamage(act::Swarm* swarm) {
    if (!swarm)
        return;
    auto* damage_mgr = act::getDamageMgrDerived(swarm);
    if (!damage_mgr || damage_mgr->getDamageType() == -1)
        return;

    auto* status = static_cast<act::DamageStatus*>(swarm->getElementState(0));
    if (auto* damage = sead::DynamicCast<act::SwarmDamageStatus>(status)) {
        s32 state = -1;
        s32 slot = -1;
        if (damage_mgr->getDamageType() == 3) {
            state = 3;
            slot = damage->mFreezeSlot;
        } else if (damage_mgr->getDamageType() == 0x12) {
            state = 2;
            slot = damage->mFireSlot;
        } else if (damage_mgr->getDamageType() == 4) {
            state = 4;
            slot = damage->mElectricSlot;
        }
        if (state != -1)
            damage->clearChemicalStatusDamage(state, slot);
        if (slot >= 0) {
            if (auto* bird = sead::DynamicCast<act::SwarmUnitBird>(swarm->mUnits[slot])) {
                if (isPendingDrop(bird))
                    return;
                act::detachSwarmBodyFromUnit(&swarm->mTargetBodies[slot]);
                createDeadUnitActorInFreeSlot(bird, state);
                return;
            }
        }
    }

    sead::Vector3f pos;
    damage_mgr->getPosition(&pos);
    sead::Vector3f dir;
    ai::getDamageImpactDir(&dir, mActor, damage_mgr);
    const s32 count = damage_mgr->getReactionType() == 4 ? 10 : 1;
    for (s32 hit = 0; hit < count; ++hit) {
        act::SwarmUnitBird* nearest = nullptr;
        f32 min_dist_sq = sead::Mathf::infinity();
        s32 slot = -1;
        const s32 num_units = swarm->mUnits.size();
        for (s32 i = 0; i < num_units; ++i) {
            auto* bird = sead::DynamicCast<act::SwarmUnitBird>(swarm->mUnits[i]);
            if (!bird || (hit > 0 && isPendingDrop(bird)) || bird->isReleased())
                continue;
            const f32 dist_sq = (pos - bird->mLocalMtx.getTranslation()).squaredLength();
            if (bird->mMode == act::SwarmUnitBird::Mode::Wander && dist_sq < 225.0f)
                bird->startFlee(pos);
            // Only the first victim may lie outside the five-unit blast radius.
            if (hit > 0 && dist_sq > 25.0f)
                continue;
            if (dist_sq < min_dist_sq) {
                min_dist_sq = dist_sq;
                nearest = bird;
                slot = i;
            }
        }
        if (!nearest)
            continue;
        if (damage_mgr->getDamageType() == 0x22) {
            nearest->release();
        } else {
            act::detachSwarmBodyFromUnit(&swarm->mTargetBodies[slot]);
            createDeadUnitActorInFreeSlot(nearest, -1);
        }
    }
}

// NON_MATCHING: ObjList's insertion sort emits extra null checks on the objects reached
// through the list nodes. All nodes in this queue are backed by allocated FlapSounds.
bool SwarmGullMove::insertPosSortedByListenerDistance(const sead::Vector3f& pos) {
    const f32 distance = getListenerDistance(pos);
    if (distance > 60.0f)
        return false;

    if (auto* sound = mFlapSounds.emplaceBack()) {
        sound->distance = distance;
        sound->pos = pos;
        return true;
    }

    // The queue is full. Only replace the farthest sound if this one is closer.
    mFlapSounds.sort(
        [](const FlapSound* a, const FlapSound* b) { return a->distance > b->distance ? 1 : 0; });
    auto* farthest = mFlapSounds.back();
    if (farthest && farthest->distance > distance) {
        farthest->distance = distance;
        farthest->pos = pos;
        return true;
    }
    return false;
}

void SwarmGullMove::emitQueuedFlapSounds() {
    if (mFlapSounds.isEmpty())
        return;
    auto* effects = mActor->getXLink();
    if (auto* user = effects ? effects->mSLinkUserInstance : nullptr) {
        xlink2::Locator locator;
        if (user->searchAsset(&locator, "flap")) {
            for (const auto& sound : mFlapSounds) {
                xlink2::HandleSLink handle;
                user->emit(locator, &handle);
                setSoundPos(handle, sound.pos);
            }
        }
    }
    mFlapSounds.clear();
}

void SwarmGullMove::leave_() {
    releaseReadyDeadUnitActors();
    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (!request.handle.isAllocatedOrFailed())
            continue;
        request.handle.deleteProc();
        if (request.unit) {
            createDeadUnitActorAtUnitTransform(request);
            request.unit->release();
        }
    }
}

void SwarmGullMove::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mCreateMaxRadius_m, "CreateMaxRadius");
    getMapUnitParam(&mCreateMinRadius_m, "CreateMinRadius");
    getMapUnitParam(&mCreateHeightRange_m, "CreateHeightRange");
    getMapUnitParam(&mRoundMaxRadius_m, "RoundMaxRadius");
    getMapUnitParam(&mRoundMinRadius_m, "RoundMinRadius");
    getMapUnitParam(&mCrySoundIntervalMin_m, "CrySoundIntervalMin");
    getMapUnitParam(&mCrySoundIntervalMax_m, "CrySoundIntervalMax");
}

// NON_MATCHING: The instance parameter pack and the temporary parameter names occupy
// different stack slots, changing how their addresses are passed to the creation helpers.
void SwarmGullMove::createDeadUnitActorInFreeSlot(act::SwarmUnitBird* unit, s32 condition_type) {
    if (!unit)
        return;
    fadeCry(unit->mCrySound);
    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (request.handle.isAllocatedOrFailed())
            continue;
        ksys::act::InstParamPack params;
        params->add(10, "@I");
        ksys::act::ActorCreator::addAITreeParam(params, condition_type, "CreateDeadConditionType");
        act::requestCreateSwarmDeadActor(mActor, &request.handle, &params);
        if (request.handle.isAllocatedOrFailed()) {
            request.unit = unit;
            request.conditionType = condition_type;
        } else {
            unit->release();
        }
        return;
    }
}

void SwarmGullMove::createDeadUnitActorAtUnitTransform(const DropRequest& request) {
    sead::Vector3f pos;
    request.unit->mLocalMtx.getTranslation(pos);
    f32 height;
    if (act::getTerrainHeight(&height, pos) == 2)
        pos.y = sead::Mathf::max(height + 0.1f, pos.y);
    sead::Vector3f rot;
    request.unit->mLocalMtx.getRotation(rot);

    ksys::act::InstParamPack params;
    params->addPosition(pos);
    params->addRotation(rot);
    params->add(10, "@I");
    ksys::act::ActorCreator::addAITreeParam(params, request.conditionType,
                                            "CreateDeadConditionType");
    act::requestCreateSwarmDeadActor(mActor, nullptr, &params);
}

}  // namespace uking::action
