#include "Game/Actor/Action/actionDestPlayerWarpBase.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

DestPlayerWarpBase::DestPlayerWarpBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mWarpDestMtx(sead::Matrix34f::ident),
      mPlayerScale(sead::Vector3f::ones) {
    mWaitOneFrame = false;
    mIsRestartPosSet = false;
    mTimer = 0.0f;
}

DestPlayerWarpBase::~DestPlayerWarpBase() = default;

bool DestPlayerWarpBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the raycast vectors and the flag update are scheduled differently, and the bit
// that is set is materialized at run time instead of being folded into an immediate constant.
// Codegen only.
void DestPlayerWarpBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mWarpDestMtx = sead::Matrix34f::ident;
    memcpy(&mPlayerScale, &sead::Vector3f::ones, sizeof(mPlayerScale));
    mWaitOneFrame = false;
    mIsRestartPosSet = false;

    auto* player = act::PlayerInfo::instance()->getPlayer();
    memcpy(&mPlayerScale, &player->getScale(), sizeof(mPlayerScale));

    calcWarpDestMtx();

    // Find the ground below the warp destination so the player is not placed in mid-air.
    {
        sead::Vector3f pos = mWarpDestMtx.getTranslation();
        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        sead::Vector3f start = pos;
        start.y += 1.0f;
        sead::Vector3f end = pos;
        end.y -= 1.0f;
        query.setStartAndEnd(start, end);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            query.getHitPosition(&start);
            mWarpDestMtx.setTranslation(start);
        }
    }

    player->setNewPlayerMtx(mWarpDestMtx);

    if (player->isRidingHorse()) {
        auto* horse_proc = act::PlayerInfo::instance()->getHorseLink().getProc(nullptr);
        if (auto* horse = sead::DynamicCast<ksys::act::Actor>(horse_proc))
            horse->setMtx(mWarpDestMtx, false, true);

        sead::DynamicCast<act::Player::RideInfo>(player->getRideInfo())->mFlags.setBit(1);
    }

    mTimer = 10.0f;
}

void DestPlayerWarpBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void DestPlayerWarpBase::loadParams_() {}

// NON_MATCHING: values are kept in different registers and the floating point operations and
// stores are scheduled in a different order. Codegen only.
void DestPlayerWarpBase::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!mWaitOneFrame) {
        mWaitOneFrame = true;
        return;
    }

    if (!isWarpDestValid()) {
        setFinished();
        return;
    }

    sead::Vector3f pos = mWarpDestMtx.getTranslation();
    if (canUpdateSavePos(pos) && act::PlayerInfo::instance()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&act::PlayerInfo::instance()->getPlayerLink(), &accessor);

        const sead::Matrix34f& mtx = accessor.getActorMtx();
        const f32 dx = pos.x - mtx.m[0][3];
        const f32 dz = pos.z - mtx.m[2][3];
        if (dx * dx + dz * dz >= 1.0f) {
            ksys::Timer::update(&mTimer, -1.0f);
            if (mTimer <= 0.0f)
                setFinished();
            return;
        }

        f32 angle;
        if (1.0f - sead::Mathf::abs(mWarpDestMtx.m[2][0]) >= sead::Mathf::epsilon()) {
            sead::Mathf::atan2(mWarpDestMtx.m[2][1], mWarpDestMtx.m[2][2]);
            angle = sead::Mathf::asin(-mWarpDestMtx.m[2][0]);
            sead::Mathf::atan2(mWarpDestMtx.m[1][0], mWarpDestMtx.m[0][0]);
        } else {
            angle = mWarpDestMtx.m[2][0] / sead::Mathf::abs(mWarpDestMtx.m[2][0]) *
                    -sead::Mathf::piHalf();
            sead::Mathf::atan2(-mWarpDestMtx.m[0][1], -mWarpDestMtx.m[2][0] * mWarpDestMtx.m[0][2]);
        }

        if (!mIsRestartPosSet) {
            setRestartPos(pos, angle);
            mIsRestartPosSet = true;
            return;
        }
        setPlayerSavePos(pos, angle);
    }
    setFinished();
}

void DestPlayerWarpBase::calcWarpDestMtx() {}

bool DestPlayerWarpBase::isWarpDestValid() {
    return false;
}

bool DestPlayerWarpBase::canUpdateSavePos(const sead::Vector3f& pos) {
    auto* mgr = ksys::world::Manager::instance();
    if (mgr && mgr->isForbidComeback(mgr->getClimate(pos)))
        return false;

    return !ksys::gdt::getFlag_PSavePosNotUpdate(false);
}

void DestPlayerWarpBase::setRestartPos(sead::Vector3f& pos, f32 angle) {
    auto* info = act::PlayerInfo::instance();
    if (!info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
    uking::act::PlayerBase::setRestartBuf(accessor, &pos, sead::Mathf::rad2deg(angle));
}

void DestPlayerWarpBase::setPlayerSavePos(const sead::Vector3f& pos, f32 angle) {
    ksys::gdt::setFlag_PlayerSavePos(pos, false);
    ksys::gdt::setFlag_PlayerSavePosAngleYDegree(sead::Mathf::rad2deg(angle), false);
}

}  // namespace uking::action
