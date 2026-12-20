#include "Game/Actor/AI/aiZokuchoSunazarashi.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// The actor the seal should lead the player towards, and the NPC it reports its state to.
const sead::FixedSafeString<64> cTargetActorName("RemainsElectric");
const sead::FixedSafeString<64> cLeaderActorName("Npc_oasis033");

}  // namespace

ZokuchoSunazarashi::ZokuchoSunazarashi(const InitArg& arg)
    : ksys::act::ai::Ai(arg),
      mMessageTransceiver(static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor)) {}

ZokuchoSunazarashi::~ZokuchoSunazarashi() = default;

// NON_MATCHING: clang assigns the NearestActorSearch and Delegate1 objects to different stack
// slots and lays the rigid body loop out as a counted loop; the searches performed and the values
// stored are identical.
bool ZokuchoSunazarashi::init_(sead::Heap* heap) {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return false;

    ksys::phys::HavokAI::instance()->unregisterCharacter(nav);

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);

    if (auto* physics = mActor->getPhysics()) {
        physics->enableContactLayer(ksys::phys::ContactLayer::SensorAttackPlayer);
        physics->enableContactLayer(ksys::phys::ContactLayer::SensorAttackCommon);

        if (auto* body_group = physics->findBodyGroupByName(sead::SafeString("Tgt"))) {
            for (s32 i = 0; i < body_group->getRigidBodies().size(); ++i) {
                if (auto* body = body_group->getRigidBodies()[i])
                    body->setExcludeFromRayCasts();
            }
        }

        // Bit 16 of the cloth flags marks the cloth as driven by a sand seal.
        if (auto* cloth_set = physics->getClothSet())
            cloth_set->mFlags |= 0x10000;
    }

    if (auto* mgr = ksys::act::BaseProcMgr::instance()) {
        {
            ksys::act::BaseProc* result = nullptr;
            ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
            sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                &search, &ksys::act::NearestActorSearch::search);
            mgr->forEachProc(cTargetActorName, delegate,
                             ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
            if (result)
                mTargetLink.acquire(result, false);
        }

        {
            ksys::act::BaseProc* result = nullptr;
            ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
            sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                &search, &ksys::act::NearestActorSearch::search);
            mgr->forEachProc(cLeaderActorName, delegate,
                             ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck |
                                 ksys::act::BaseProcMgr::ProcFilter::Initializing);
            if (result)
                mLeaderLink.acquire(result, false);

            if (!mActor->getConnectedCalcChild())
                mActor->setConnectedCalcChild(result, false);
        }
    }

    return true;
}

void ZokuchoSunazarashi::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mLeaderLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLeaderLink, &accessor);
        if (accessor.isStateSleep())
            accessor.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    if (auto* lod_state = mActor->getLodState())
        lod_state->getFlags26().set(1);

    if (auto* controller = mActor->getCharacterController()) {
        controller->mFlags2.set(0x10);
        controller->setColImpulseScale(0.0f);
    }

    if (auto* nav = mActor->getNavMeshCharacter()) {
        if (!nav->mHavokAI)
            ksys::phys::HavokAI::instance()->registerCharacter(nav);
    }

    mIsFollowing = false;
    mSentFacingForwardMessage = false;
    mSentFacingBackwardMessage = false;

    changeToWaitState();
}

// NON_MATCHING: clang places the sendMessage MessageType temporary four bytes lower on the stack;
// the message type, destination and arguments are identical.
void ZokuchoSunazarashi::leave_() {
    if (mActor->getConnectedCalcChild())
        mActor->resetConnectedCalcChild(false);

    if (auto* controller = mActor->getCharacterController()) {
        controller->setSpeed(0.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
        controller->setColImpulseScale(1.0f);
    }

    if (auto* nav = mActor->getNavMeshCharacter())
        nav->resetSearchResult();

    if (mLeaderLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLeaderLink, &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x8000090), nullptr, false);
    }
}

void ZokuchoSunazarashi::loadParams_() {
    getStaticParam(&mPlayerLostDis_s, "PlayerLostDis");
    getStaticParam(&mLeadPlayerAngle_s, "LeadPlayerAngle");
    getStaticParam(&mMoveTargetDist_s, "MoveTargetDist");
    getStaticParam(&mStopMoveDist_s, "StopMoveDist");
    getStaticParam(&mStayAwayDist_s, "StayAwayDist");
}

// NON_MATCHING: clang assigns the NearestActorSearch and Delegate1 objects to different stack
// slots and allocates the ASList and object id registers differently; the searches performed and
// the values written to the AS list are identical.
void ZokuchoSunazarashi::calc_() {
    if (!mLeaderLink.hasProc()) {
        if (auto* mgr = ksys::act::BaseProcMgr::instance()) {
            ksys::act::BaseProc* result = nullptr;
            ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
            sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                &search, &ksys::act::NearestActorSearch::search);
            mgr->forEachProc(cLeaderActorName, delegate,
                             ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck |
                                 ksys::act::BaseProcMgr::ProcFilter::Initializing);
            if (result) {
                mLeaderLink.acquire(result, false);
                mActor->setConnectedCalcChild(result, false);
            }
        }
    }

    if (auto* controller = mActor->getCharacterController()) {
        ksys::phys::MaterialMask mask(*controller->getMaterialMask());
        const bool is_sand = uking::act::isMaterialSoilSandOrHeavySand(mask);

        auto* as_list = mActor->getASList();
        as_list->setObjectStateFlag(0x42, 0xa, is_sand, 0);
        as_list->setObjectValue(0xa, 0, controller->getSpeed() / 30.0f);
        as_list->setObjectValue(0x2, 0, 0.0f);
    }

    if (mLeaderLink.hasProcInCalcState()) {
        if (auto* mgr = ksys::act::BaseProcMgr::instance()) {
            if (!mTargetLink.hasProc()) {
                ksys::act::BaseProc* result = nullptr;
                ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
                sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                    &search, &ksys::act::NearestActorSearch::search);
                mgr->forEachProc(cTargetActorName, delegate,
                                 ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
                if (result)
                    mTargetLink.acquire(result, false);
            }
        }

        updateFollowPlayer();
    } else {
        changeToWaitState();
    }
}

void ZokuchoSunazarashi::updateMoveToTargetMaybe(f32 dist, const sead::Vector3f& goal) {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return;

    const u8 state = nav->getState();

    // Bits of NavMeshCharacter::mFlags that block the nav mesh movement.
    static constexpr u32 cBlockingNavMeshFlags = 0x41000;

    if (isCurrentChild("ナビメッシュ移動")) {
        const sead::Vector3f result_pos = nav->getSearchResultPos();
        if (state == 1) {
            getCurrentChild()->setDynamicParam(result_pos, "TargetPos");
        } else if (state == 2) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(goal, "TargetPos", -1);
            changeChild("移動", &pack);
            return;
        }
    } else if (isCurrentChild("移動")) {
        if (state == 1) {
            const sead::Vector3f result_pos = nav->getSearchResultPos();
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(result_pos, "TargetPos", -1);
            changeChild("ナビメッシュ移動", &pack);
            return;
        }
        getCurrentChild()->setDynamicParam(goal, "TargetPos");
    } else {
        if (!(dist > *mStopMoveDist_s * 1.5f))
            return;

        if (!(nav->mFlags & cBlockingNavMeshFlags)) {
            if (auto* nav_now = mActor->getNavMeshCharacter())
                nav_now->setGoalPos(goal);
            mFollowTimer.reset(15.0f);
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(goal, "TargetPos", -1);
        changeChild("移動", &pack);

        if (mLeaderLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mLeaderLink, &accessor);
            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                            ksys::MessageType(0x800008f), nullptr, true);
        }
        return;
    }

    if (!(mFollowTimer.value <= sead::Mathf::epsilon())) {
        mFollowTimer.update();
        if (mFollowTimer.value <= sead::Mathf::epsilon()) {
            if (auto* nav_now = mActor->getNavMeshCharacter())
                nav_now->setGoalPos(goal);
            mFollowTimer.reset(15.0f);
        }
    }
}

// NON_MATCHING: pure codegen difference. clang assigns the local vectors to different
// floating-point registers, lays the following and not-following blocks out in the opposite order
// and uses a sixteen byte smaller frame; the computations and control flow are identical.
void ZokuchoSunazarashi::updateFollowPlayer() {
    if (mActor->getAiInhibitor())
        return;

    if (auto* map_object = mActor->getMapObject()) {
        if (map_object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
            return;
    }

    sead::Vector3f goal = mActor->getMtx().getTranslation();
    sead::Vector3f player_pos = sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess player;
    auto* player_info = uking::act::PlayerInfo::instance();
    if (player_info && mTargetLink.hasProc()) {
        ksys::act::acquireActor(&player_info->getPlayerLink(), &player);

        ksys::act::ActorLinkConstDataAccess target;
        ksys::act::acquireActor(&mTargetLink, &target);

        if (player.hasProc() && target.hasProc()) {
            player_pos = player.getActorMtx().getTranslation();

            if (uking::act::PlayerBase::isRidingSandSeal(player)) {
                const sead::Vector3f target_pos = target.getActorMtx().getTranslation();
                sead::Vector3f dir = target_pos - player_pos;
                dir.normalize();

                goal = player_pos + dir * *mMoveTargetDist_s;
                if (sead::Mathf::sqrt(ksys::util::sqXZDistance(goal, target_pos)) <
                    *mStayAwayDist_s) {
                    goal = target_pos - dir * *mStayAwayDist_s;
                }

                if (mIsFollowing) {
                    if (auto* nav = mActor->getNavMeshCharacter())
                        nav->setGoalPos(goal);
                    mFollowTimer.reset(15.0f);
                    mIsFollowing = false;

                    if (mLeaderLink.hasProc()) {
                        ksys::act::ActorLinkConstDataAccess accessor;
                        ksys::act::acquireActor(&mLeaderLink, &accessor);
                        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                        ksys::MessageType(0x8000089), nullptr,
                                                        true);
                    }
                } else if (sead::Mathf::sqrt(ksys::util::sqXZDistance(player_pos, target_pos)) >
                           *mPlayerLostDis_s) {
                    ksys::act::ActorLinkConstDataAccess seal;
                    uking::act::PlayerBase::getSandSealActor(player, &seal);
                    if (seal.hasProc()) {
                        const sead::Vector3f seal_base = seal.getActorMtx().getBase(2);
                        const f32 dot = dir.dot(seal_base);
                        const sead::Vector3f cross = dir.cross(seal_base);

                        f32 angle = sead::Mathf::atan2(cross.length(), dot);
                        if (!(angle >= *mLeadPlayerAngle_s || mSentFacingForwardMessage)) {
                            mSentFacingForwardMessage = true;
                            ksys::act::ActorLinkConstDataAccess accessor;
                            ksys::act::acquireActor(&mLeaderLink, &accessor);
                            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                            ksys::MessageType(0x800008b), nullptr,
                                                            true);
                        } else if (angle > *mLeadPlayerAngle_s * 2.0f &&
                                   mSentFacingForwardMessage) {
                            mSentFacingForwardMessage = false;
                        }

                        angle = sead::Mathf::atan2(seal_base.cross(dir).length(), -dot);
                        if (!(angle >= *mLeadPlayerAngle_s || mSentFacingBackwardMessage)) {
                            mSentFacingBackwardMessage = true;
                            ksys::act::ActorLinkConstDataAccess accessor;
                            ksys::act::acquireActor(&mLeaderLink, &accessor);
                            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                            ksys::MessageType(0x800008c), nullptr,
                                                            true);
                        } else if (angle > *mLeadPlayerAngle_s * 2.0f &&
                                   mSentFacingBackwardMessage) {
                            mSentFacingBackwardMessage = false;
                        }
                    }
                }
            } else {
                if (mIsFollowing) {
                    goal = mFollowTargetPos;
                } else {
                    mFollowTargetPos = player_pos;
                    if (auto* nav = mActor->getNavMeshCharacter())
                        nav->setGoalPos(mFollowTargetPos);
                    mFollowTimer.reset(15.0f);
                    mIsFollowing = true;

                    if (mLeaderLink.hasProc()) {
                        ksys::act::ActorLinkConstDataAccess accessor;
                        ksys::act::acquireActor(&mLeaderLink, &accessor);
                        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                                        ksys::MessageType(0x800008a), nullptr,
                                                        true);
                    }

                    goal = mFollowTargetPos;
                }
            }
        }

        auto* nav = mActor->getNavMeshCharacter();
        if ((nav && nav->getState() == 3) || !mActor->getASList()->isObjectState(0x42, 0xa)) {
            goal = player_pos;
            if (nav)
                nav->setGoalPos(goal);
            mFollowTimer.reset(15.0f);
        }
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const f32 dist = sead::Mathf::sqrt(ksys::util::sqXZDistance(goal, actor_pos));

    if (isCurrentChild("移動") || isCurrentChild("ナビメッシュ移動")) {
        if (dist < *mStopMoveDist_s && mIsFollowing) {
            changeToStopState();
            return;
        }
    }

    if (isCurrentChild("停止")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeToWaitState();
    } else {
        updateMoveToTargetMaybe(dist, goal);
    }
}

// NON_MATCHING: clang places the sendMessage MessageType temporary four bytes lower on the stack;
// the message type, destination and arguments are identical.
void ZokuchoSunazarashi::changeToStopState() {
    if (isCurrentChild("停止"))
        return;

    if (auto* nav = mActor->getNavMeshCharacter())
        nav->resetSearchResult();

    changeChild("停止", nullptr);

    if (mLeaderLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLeaderLink, &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x800008d), nullptr, true);
    }
}

// NON_MATCHING: clang places the sendMessage MessageType temporary four bytes lower on the stack;
// the message type, destination and arguments are identical.
void ZokuchoSunazarashi::changeToWaitState() {
    if (isCurrentChild("待機"))
        return;

    changeChild("待機", nullptr);

    if (mLeaderLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLeaderLink, &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x800008e), nullptr, true);
    }
}

}  // namespace uking::ai
