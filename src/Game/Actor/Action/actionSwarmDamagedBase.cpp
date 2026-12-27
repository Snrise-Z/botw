#include "Game/Actor/Action/actionSwarmDamagedBase.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

SwarmDamagedBase::SwarmDamagedBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SwarmDamagedBase::~SwarmDamagedBase() = default;

bool SwarmDamagedBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SwarmDamagedBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }

    if (auto* controller = swarm->getCharacterController()) {
        sead::Vector3f velocity;
        controller->getVelocity(&velocity);
        const f32 min_speed = *mRiseSpeedMin_s * 30.0f;
        if (velocity.y < min_speed)
            velocity.y = min_speed;
        controller->setVelocity(velocity);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }

    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        if (auto* unit = swarm->mUnits[i]) {
            unit->mSubAccRate =
                sead::GlobalRandom::instance()->getF32Range(*mSubAccRateMin_s, *mSubAccRateMax_s);
        }
    }
    mTimer.reset(0.0f, 1.0f);
}

inline void SwarmDamagedBase::finishPendingDrops() {
    updateDropActorCreation();
    // Unfinished requests can no longer follow their units. Reissue them at the final position.
    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (!request.handle.isAllocatedOrFailed())
            continue;
        request.handle.deleteProc();
        if (request.unit) {
            requestCreateDropActorAtMemberPos(request);
            request.unit->release();
        }
    }
}

void SwarmDamagedBase::calc_() {
    updateDropActorCreation();
    if (isFinished() || isFailed())
        return;

    auto* swarm = static_cast<act::Swarm*>(mActor);
    if (swarm->mNumActiveUnits == 0) {
        setFinished();
        return;
    }

    updateSwarmMembersMove(swarm);
    if (mTimer.value > *mTime_s) {
        finishPendingDrops();
        setFinished();
    } else {
        mTimer.update();
    }

    if (act::isAnySwarmCollisionSlotColliding(swarm)) {
        if (mTimer.value > *mIgnoreHitGroundTime_s) {
            finishPendingDrops();
            setFailed();
        } else if (act::countSwarmCollidingSlots(swarm) == 4) {
            finishPendingDrops();
            setFailed();
        }
    }
}

void SwarmDamagedBase::updateDropActorCreation() {
    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (request.handle.isProcReady()) {
            auto* actor = sead::DynamicCast<act::DynamicActor>(request.handle.releaseAndWakeProc());
            auto* unit = request.unit;
            if (!actor || !unit)
                continue;

            auto mtx = unit->mLocalMtx;
            auto pos = mtx.getTranslation();
            f32 height;
            if (act::getTerrainHeight(&height, pos) == 2 && pos.y < height + 0.1f) {
                pos.y = height + 0.1f;
                mtx.setTranslation(pos);
            }
            actor->setMatrix(mtx, nullptr);
            actor->setVelocity(&unit->mVelocity.mean, nullptr);
            act::setSwarmDropTableParam(actor);
            unit->release();
        } else if (request.handle.hasProcCreationFailed()) {
            request.handle.deleteProcIfFailed();
        }
    }
}

void SwarmDamagedBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void SwarmDamagedBase::loadParams_() {
    getStaticParam(&mIgnoreHitGroundTime_s, "IgnoreHitGroundTime");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseSpeedMin_s, "RiseSpeedMin");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mIsCreateDeadActor_s, "IsCreateDeadActor");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mPatternID_m, "PatternID");
}

void SwarmDamagedBase::updateSwarmMembersMove(act::Swarm* swarm) {
    act::updateSwarmMembersMoveNoised(swarm, nullptr, nullptr, nullptr, false, *mSpeed_s);
    act::rotateSwarmUnitsFrontToVelocity(swarm, sead::Vector3f::ey);
}

static void addSwarmDropCondition(ksys::act::InstParamPack& params, s32 condition_type) {
    ksys::act::ActorCreator::addAITreeParam(params, condition_type, "CreateDeadConditionType");
    params->add(sead::SafeString("Swarm"), "DropTable");
}

void SwarmDamagedBase::requestCreateDropActorAtMemberPos(const DropRequest& request) {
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
    addSwarmDropCondition(params, request.conditionType);
    act::requestCreateSwarmDeadActor(mActor, nullptr, &params);
}

void SwarmDamagedBase::requestCreateDropActor(act::SwarmUnitBase* unit, s32 condition_type) {
    if (!unit)
        return;
    if (!*mIsCreateDeadActor_s) {
        unit->release();
        return;
    }

    for (s32 i = 0; i < mDropRequests.size(); ++i) {
        auto& request = mDropRequests[i];
        if (request.handle.isAllocatedOrFailed())
            continue;
        ksys::act::InstParamPack params;
        params->add(10, "@I");
        addSwarmDropCondition(params, condition_type);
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

bool SwarmDamagedBase::isUnitPendingDropCreation(const act::SwarmUnitBase* unit) const {
    for (const auto& request : mDropRequests) {
        if (request.unit == unit)
            return true;
    }
    return false;
}

}  // namespace uking::action
