#include "Game/Actor/AI/aiRemainsWaterBattleRoot.h"

#include "Game/Actor/AI/aiRemainsWaterBattleInfo.h"
#include "Game/Actor/IceMakerMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
constexpr f32 cPushScaleXZ = 1.0f / 6.0f;
constexpr f32 cPushScaleY = -1.0f / 12.0f;
}  // namespace

// Message 0x08000069: sent when one of the boss's weak points is broken.
static constexpr u32 cWeakPointBrokenMessageType = 0x08000069;

RemainsWaterBattleRoot::RemainsWaterBattleRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RemainsWaterBattleRoot::~RemainsWaterBattleRoot() = default;

bool RemainsWaterBattleRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsWaterBattleRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mCallClearDemoTimer.reset(0.0f, -1.0f);
    mBulletSuppressionTimer.reset(*mFirstBulletTimer_s, -1.0f);

    mDamageSequenceRequested = false;
    mReleaseBulletsRequested = false;
    mWeakPointBroken = false;

    mContactHeight = 0.0f;
    mPlayerTouched = false;
    mIsPlayerOnWaterfall = false;
    mIsPlayerDying = false;
    mPlayerRecovered = false;

    selectBattleChild();

    mResidentEvent.initWithName(mActor, "Demo344_1", "Demo344_1");
    mResidentEvent.loadEvent();
}

void RemainsWaterBattleRoot::leave_() {
    mResidentEvent.unloadEvent();
}

void RemainsWaterBattleRoot::loadParams_() {
    getStaticParam(&mCallClearDemoTimer_s, "CallClearDemoTimer");
    getStaticParam(&mAfterDamageTimer_s, "AfterDamageTimer");
    getStaticParam(&mAfterPaooonTimer_s, "AfterPaooonTimer");
    getStaticParam(&mAfterHellTimer_s, "AfterHellTimer");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

void RemainsWaterBattleRoot::selectBattleChild() {
    auto* info = getBattleInfo();
    if (!info)
        return;

    switch (info->mBattleState) {
    case 1:
        if (!isCurrentChild("攻撃中"))
            changeChild("攻撃中", nullptr);
        break;
    case 0:
        if (!isCurrentChild("生成中"))
            changeChild("生成中", nullptr);
        break;
    case 2:
        if (!isCurrentChild("へたれ中"))
            changeChild("へたれ中", nullptr);
        break;
    default:
        break;
    }
}

// NON_MATCHING: codegen only. clang uses a different callee-saved register for the prologue and
// epilogue, merges the two stores of the timer reset into one pair store and lays out the
// inverted isChangeable branch block differently; all calls, values and control flow are the
// same.
void RemainsWaterBattleRoot::calc_() {
    if (!(mCallClearDemoTimer.getValue() <= sead::Mathf::epsilon()) &&
        !getActor()->getAiInhibitor()) {
        auto* object = getActor()->getMapObject();
        if (!object || !object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)) {
            mCallClearDemoTimer.update();
            if (mCallClearDemoTimer.getValue() <= sead::Mathf::epsilon()) {
                mResidentEvent.sendMessageToEventMgrActor(getActor());
                mCallClearDemoTimer.reset(2.0f * *mCallClearDemoTimer_s + 1.0f, -1.0f);
            }
        }
    }

    bool is_battle_state_child =
        isCurrentChild("生成中") || isCurrentChild("攻撃中") || isCurrentChild("へたれ中");
    if (!is_battle_state_child)
        is_battle_state_child = isCurrentChild("ダメージ");

    auto* info = getBattleInfo();
    if (!info)
        return;

    info->mIsBulletFireSuppressed = false;
    if (!(mBulletSuppressionTimer.getValue() <= sead::Mathf::epsilon())) {
        mBulletSuppressionTimer.update();
        if (!(mBulletSuppressionTimer.getValue() <= sead::Mathf::epsilon()))
            info->mIsBulletFireSuppressed = true;
    }

    updatePlayerStateFlags();

    if (mIsPlayerOnWaterfall || mIsPlayerDying)
        info->mIsBulletFireSuppressed = true;

    if (mPlayerRecovered || mReleaseBulletsRequested) {
        mReleaseBulletsRequested = false;
        info->mIsBulletFireSuppressed = true;
        info->mShouldReleaseBullets = true;
    }

    auto* child = getCurrentChild();

    if (info->mBrokenWeakPointCount >= 4 && is_battle_state_child) {
        mPlayerTouched = false;
        mWeakPointBroken = false;
        mCallClearDemoTimer.reset(*mCallClearDemoTimer_s, -1.0f);
        changeChild("正常化", nullptr);
        return;
    }

    if (is_battle_state_child) {
        if (!(mContactTimer.getValue() <= sead::Mathf::epsilon())) {
            info->mIsBulletFireSuppressed = true;
            mContactTimer.update();
            if (mContactTimer.getValue() <= sead::Mathf::epsilon())
                mPlayerTouched = true;
        }
        if (!mPlayerTouched)
            checkPlayerContact();
    }

    if (mPlayerTouched && is_battle_state_child) {
        changeToTrumpetCryChild();
        return;
    }

    if (mWeakPointBroken) {
        const bool is_damage_child = isCurrentChild("ダメージ");
        mWeakPointBroken = false;
        if (!is_damage_child) {
            mDamageSequenceRequested = true;
            changeChild("ダメージ", nullptr);
            return;
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("正常化"))
            selectBattleChild();
    } else if (child->isChangeable() && is_battle_state_child) {
        if (!isCurrentChild("ダメージ"))
            selectBattleChild();
    }

    if (!mDamageSequenceRequested)
        return;

    if (isCurrentChild("ダメージ")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (uking::act::PlayerInfo::getPlayerMaybe(&accessor) &&
            uking::act::PlayerBase::isParagliderOut(accessor)) {
            const sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

            sead::Vector3f dir = player_pos - actor_pos;
            dir.y = 0.0f;
            const f32 dist = dir.length();
            if (dist > 0.0f)
                dir *= 1.0f / dist;

            if (dist < 5.0f) {
                dir = sead::Vector3f(0.0f, 0.0f, 0.0f);
            } else {
                const f32 len = dir.length();
                if (len > 0.0f)
                    dir *= cPushScaleXZ / len;
            }

            dir.y = cPushScaleY;
            accessor.applyExtraMoveVec(dir, player_pos, 1.0f);
        }
    } else {
        mDamageSequenceRequested = false;
    }
}

void RemainsWaterBattleRoot::updatePlayerStateFlags() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!uking::act::PlayerInfo::getPlayerMaybe(&accessor))
        return;

    const sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();
    if (!(mContactTimer.getValue() <= sead::Mathf::epsilon()) && mContactHeight > player_pos.y)
        mPlayerTouched = true;

    if (uking::act::PlayerBase::isWaterFallActiveMaybe(accessor)) {
        mIsPlayerOnWaterfall = true;
    } else if (mIsPlayerOnWaterfall) {
        if (uking::act::PlayerBase::isZoraRiding(accessor) ||
            uking::act::PlayerBase::isSwimming(accessor) ||
            uking::act::PlayerBase::isClimbingMaybe(accessor) ||
            uking::act::isBgGroundHitFromAccess(accessor)) {
            mIsPlayerOnWaterfall = false;
            mReleaseBulletsRequested = true;
        }
    }

    if (uking::act::PlayerBase::isDyingOrRespawning(accessor)) {
        mPlayerRecovered = !mIsPlayerDying;
        mIsPlayerDying = true;
    } else {
        if (mPlayerRecovered || mIsPlayerDying) {
            mBulletSuppressionTimer.reset(*mAfterHellTimer_s, -1.0f);
            mReleaseBulletsRequested = true;
        }
        mPlayerRecovered = false;
        mIsPlayerDying = false;
    }
}

void RemainsWaterBattleRoot::checkPlayerContact() {
    auto* actor = getActor();
    if (actor->getAiInhibitor())
        return;

    if (auto* object = actor->getMapObject();
        object && object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        return;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    auto* collision_info = body->getCollisionInfo();
    if (!collision_info)
        return;

    auto& colliding_bodies = collision_info->getCollidingBodies();
    if (colliding_bodies.isEmpty())
        return;

    auto* colliding = colliding_bodies.front();
    collision_info->lock();
    for (; colliding; colliding = colliding_bodies.next(colliding)) {
        auto* other_body = colliding->bodies[1];
        auto* user_tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(other_body->getUserTag());
        if (!user_tag)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        user_tag->acquireActor(&accessor);
        if (accessor.isPlayerProfile()) {
            mPlayerTouched = true;
            break;
        }
    }
    collision_info->unlock();
}

void RemainsWaterBattleRoot::changeToTrumpetCryChild() {
    mPlayerTouched = false;
    mIsPlayerOnWaterfall = false;
    mContactTimer.reset(0.0f, 0.0f);
    mBulletSuppressionTimer.reset(*mAfterPaooonTimer_s, -1.0f);

    if (auto* info = getBattleInfo())
        info->mShouldReleaseBullets = true;

    ksys::act::ai::InlineParamPack params;
    params.addBool(false, "IsTargetLost", -1);
    changeChild("パオーン", &params);
}

bool RemainsWaterBattleRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cWeakPointBrokenMessageType) {
        mWeakPointBroken = true;

        if (auto* info = getBattleInfo()) {
            ++info->mBrokenWeakPointCount;
            info->mShouldReleaseBullets = true;
        }

        mBulletSuppressionTimer.reset(*mAfterDamageTimer_s, -1.0f);
        mIsPlayerOnWaterfall = false;

        if (auto* ice_maker = IceMakerMgr::instance())
            ice_maker->requestRemoveAllIceBlocks();

        return true;
    }

    return false;
}

}  // namespace uking::ai
