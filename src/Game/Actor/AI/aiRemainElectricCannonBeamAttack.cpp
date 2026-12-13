#include "Game/Actor/AI/aiRemainElectricCannonBeamAttack.h"

#include <math/seadVector.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

// The two actors whose nearest instances this AI keeps links to.
const sead::FixedSafeString<64> cNearestNpcActorName("Npc_oasis033");
const sead::FixedSafeString<64> cNearestSandSealActorName("Animal_SunazarashiSP_B");

}  // namespace

RemainElectricCannonBeamAttack::RemainElectricCannonBeamAttack(const InitArg& arg)
    : ksys::act::ai::Ai(arg),
      mMessageTransceiver(*static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor)) {}

RemainElectricCannonBeamAttack::~RemainElectricCannonBeamAttack() {
    if (mNpcLink.hasProc())
        mNpcLink.reset();
    if (mSandSealLink.hasProc())
        mSandSealLink.reset();
}

bool RemainElectricCannonBeamAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang keeps the sendMessage MessageType temporary in a different stack slot
// (four bytes lower); the value passed and all logic are identical.
void RemainElectricCannonBeamAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    acquireNearestNamedActorLinks();

    if (mNpcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNpcLink, &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x8000085), nullptr, true);
    }

    changeChild("溜め");
    mFlags.set(Flag::Changeable);
}

void RemainElectricCannonBeamAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainElectricCannonBeamAttack::loadParams_() {}

// NON_MATCHING: clang orders the NearestActorSearch and Delegate1 locals differently on the stack
// and calls the (empty) NearestActorSearch destructor for each search; the searches and links
// acquired are identical.
void RemainElectricCannonBeamAttack::acquireNearestNamedActorLinks() {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    if (!mgr)
        return;

    if (!mNpcLink.hasProc()) {
        ksys::act::BaseProc* result = nullptr;
        ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
        sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
            &search, &ksys::act::NearestActorSearch::operator());
        mgr->forEachProc(cNearestNpcActorName, delegate,
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        if (result)
            mNpcLink.acquire(result, false);
    }

    if (!mSandSealLink.hasProc()) {
        ksys::act::BaseProc* result = nullptr;
        ksys::act::NearestActorSearch search("", mActor, &result, sead::Vector3f::zero);
        sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
            &search, &ksys::act::NearestActorSearch::operator());
        mgr->forEachProc(cNearestSandSealActorName, delegate,
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        if (result)
            mSandSealLink.acquire(result, false);
    }
}

// NON_MATCHING: clang keeps the WillBeProtected result spilled to the stack and schedules the
// target position component stores differently; the values stored and the logic are identical.
void RemainElectricCannonBeamAttack::calc_() {
    acquireNearestNamedActorLinks();

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (isCurrentChild("発射") && mNpcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNpcLink, &accessor);
        const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
        child->setDynamicParam(pos, "SafePos");
    } else if (isCurrentChild("予兆")) {
        f32 threshold = 0.0f;
        if (auto* global = ksys::act::GlobalParameter::instance()) {
            if (global->getGlobalParam())
                threshold = global->getGlobalParam()->mGerudoQueenSafetyAreaRadius.ref();
        }

        auto* player_info = uking::act::PlayerInfo::instance();
        bool will_be_protected = false;
        if (mNpcLink.hasProc() && player_info) {
            auto& player_link = player_info->getPlayerLink();
            if (player_link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&player_link, &accessor);
                f32 dist = threshold;
                if (uking::act::PlayerBase::isRidingSandSeal(accessor))
                    dist += 0.25f;
                will_be_protected =
                    uking::act::isLinkWithinDistOfLink(dist, &player_link, &mNpcLink);
            }
        }
        child->setDynamicParamImpl(
            &will_be_protected, "WillBeProtected",
            &ksys::act::ai::ParamPack::setAITreeVariable<bool, ksys::AIDefParamType::Bool>);
    }

    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("溜め"))
        changeToOmenChild();
    else if (isCurrentChild("予兆"))
        changeToFireChild();
    else if (isCurrentChild("発射"))
        setFinished();
}

void RemainElectricCannonBeamAttack::changeToOmenChild() {
    if (mNpcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNpcLink, &accessor);
        mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x8000086), nullptr, true);
    }

    f32 threshold = 0.0f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (global->getGlobalParam())
            threshold = global->getGlobalParam()->mGerudoQueenSafetyAreaRadius.ref();
    }

    auto* player_info = uking::act::PlayerInfo::instance();
    bool will_be_protected = false;
    if (mNpcLink.hasProc() && player_info) {
        auto& player_link = player_info->getPlayerLink();
        if (player_link.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&player_link, &accessor);
            f32 dist = threshold;
            if (uking::act::PlayerBase::isRidingSandSeal(accessor))
                dist += 0.25f;
            will_be_protected = uking::act::isLinkWithinDistOfLink(dist, &player_link, &mNpcLink);
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(will_be_protected, "WillBeProtected", -1);
    changeChild("予兆", &pack);
}

// NON_MATCHING: clang assigns the IsProtected result to a different register, orders the target
// position component stores and the floating point additions differently; the values computed and
// the logic are identical.
void RemainElectricCannonBeamAttack::changeToFireChild() {
    sead::Vector3f player_pos = sead::Vector3f::zero;
    if (auto* player_info = uking::act::PlayerInfo::instance()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&player_info->getPlayerLink(), &accessor);
        if (accessor.hasProc())
            player_pos = accessor.getActorMtx().getTranslation();
    }

    sead::Vector3f safe_pos = sead::Vector3f::zero;
    if (mNpcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNpcLink, &accessor);
        if (accessor.hasProc())
            safe_pos = accessor.getActorMtx().getTranslation();
    }

    sead::Vector3f target_pos = sead::Vector3f::zero;

    f32 threshold = 0.0f;
    if (auto* global = ksys::act::GlobalParameter::instance()) {
        if (global->getGlobalParam())
            threshold = global->getGlobalParam()->mGerudoQueenSafetyAreaRadius.ref();
    }

    bool is_protected = false;
    auto* player_info = uking::act::PlayerInfo::instance();
    if (mNpcLink.hasProc() && player_info) {
        auto& player_link = player_info->getPlayerLink();
        if (player_link.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&player_link, &accessor);
            f32 dist = threshold;
            if (uking::act::PlayerBase::isRidingSandSeal(accessor))
                dist += 0.25f;
            is_protected = uking::act::isLinkWithinDistOfLink(dist, &player_link, &mNpcLink);
        }
    }

    if (is_protected) {
        target_pos = safe_pos;
        sead::Vector3f dir = mActor->getMtx().getTranslation() - safe_pos;
        dir.normalize();
        target_pos += threshold * dir;
    } else {
        target_pos = player_pos;
    }

    if (mNpcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNpcLink, &accessor);
        if (is_protected) {
            mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(),
                                            ksys::MessageType(0x8000087), nullptr, true);
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(is_protected, "IsProtected", -1);
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addVec3(safe_pos, "SafePos", -1);
    changeChild("発射", &pack);
}

}  // namespace uking::ai
