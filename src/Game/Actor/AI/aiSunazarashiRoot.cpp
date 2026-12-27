#include "Game/Actor/AI/aiSunazarashiRoot.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actOnGroundContact.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

SunazarashiRoot::SunazarashiRoot(const InitArg& arg) : PreyRoot(arg) {}

SunazarashiRoot::~SunazarashiRoot() = default;

SunazarashiRoot::AttentionBinder::~AttentionBinder() = default;

bool SunazarashiRoot::init_(sead::Heap* heap) {
    return PreyRoot::init_(heap);
}

void SunazarashiRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyRoot::enter_(params);
}

void SunazarashiRoot::leave_() {
    PreyRoot::leave_();
}

void SunazarashiRoot::loadParams_() {
    PreyRoot::loadParams_();
    getStaticParam(&mStunNoiseLevel_s, "StunNoiseLevel");
    getStaticParam(&mClashSpeed_s, "ClashSpeed");
    getStaticParam(&mClashAngle_s, "ClashAngle");
    getStaticParam(&mEnableHangAlways_s, "EnableHangAlways");
    getMapUnitParam(&mForbidSystemDeleteDistance_m, "ForbidSystemDeleteDistance");
    getAITreeVariable(&mSunazarashiReturnPos_a, "SunazarashiReturnPos");
}

// NON_MATCHING: the compiler exchanges the factors of dir.z * velocity.x in the cross
// product. The minimum angle test and the cooldown branches are unchanged.
bool SunazarashiRoot::isTowingIntoSteepWall() {
    if (!isCurrentChild("牽引"))
        return false;

    if (auto* cc = mActor->getCharacterController()) {
        const s32 count = act::getNumSteepContactsForActor(mActor);
        f32 angle = sead::Mathf::pi();
        for (s32 i = 0; i < count; ++i) {
            const auto* contact = act::getSteepContact(mActor, i);
            if (!contact)
                continue;

            auto wall_pos = contact->position;
            const auto pos = mActor->getMtx().getTranslation();
            wall_pos.y = pos.y;
            const auto dir = wall_pos - pos;
            const f32 dot = dir.dot(cc->mVelocity);
            const f32 wall_angle = sead::Mathf::atan2(dir.cross(cc->mVelocity).length(), dot);
            if (angle > wall_angle)
                angle = wall_angle;
        }

        if (angle < *mClashAngle_s) {
            if (mPreviousWallAngle - angle >= sead::Mathf::deg2rad(3.0f) &&
                cc->getSpeed() > *mClashSpeed_s * 30.0f && !mClashSuppressed)
                return true;
            mClashSuppressed = true;
            mClashCooldown = 30.0f;
            return false;
        }
        mPreviousWallAngle = angle;
    }

    if (mClashCooldown > 0.0f) {
        ksys::Timer::update(&mClashCooldown, -1.0f);
        if (mClashCooldown <= 0.0f) {
            mClashSuppressed = false;
            mPreviousWallAngle = sead::Mathf::pi();
        }
    }
    return false;
}

void SunazarashiRoot::changeToInitialState() {
    if (auto* info = act::PlayerInfo::instance()) {
        ksys::act::ActorLinkConstDataAccess player;
        ksys::act::acquireActor(&info->getPlayerLink(), &player);
        if (player.hasProc() && act::PlayerBase::isRidingSandSeal(player) &&
            act::PlayerBase::isRidingThisSandSeal(player, mActor)) {
            mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsInSandstorm);
            mReturnToSandTimer = 150.0f;
            mReturnPosSampleTimer.reset(0.0f, 1.0f);
            mClashSuppressed = false;
            mPreviousWallAngle = sead::Mathf::pi();
            changeChild("牽引", nullptr);
            return;
        }
    }
    PreyRoot::changeToNormalAction();
}

}  // namespace uking::ai
