#include "Game/Actor/AI/aiZoraHeroRelicBattleRidePlayer.h"

#include <math/seadVector.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actHeroRelicBattleMessage.h"
#include "Game/Actor/actZoraHeroShowMsgUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
// Message sent to ask the rider to jump.
constexpr u32 cJumpRequestMessageType = 0x1800006a;
}  // namespace

ZoraHeroRelicBattleRidePlayer::ZoraHeroRelicBattleRidePlayer(const InitArg& arg) : Ai(arg) {}

// NON_MATCHING: the original inlines MessageReceiverTargetNotice::~MessageReceiverTargetNotice()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
ZoraHeroRelicBattleRidePlayer::~ZoraHeroRelicBattleRidePlayer() = default;

bool ZoraHeroRelicBattleRidePlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ZoraHeroRelicBattleRidePlayer::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ZoraHeroRelicBattleRidePlayer::loadParams_() {
    getAITreeVariable(&mZoraHeroShowMsgUnit_a, "ZoraHeroShowMsgUnit");
}

void ZoraHeroRelicBattleRidePlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mJumpRequested = false;
    mTargetLink.reset();
    mPendingTargetLink.reset();
    mCandidateTargetLink.reset();
    changeToWaitChildAtForwardPos();
}

// NON_MATCHING: pure codegen difference. The instruction scheduler orders the matrix-vector
// loads and multiplies of the forward position differently; the resulting position is identical.
void ZoraHeroRelicBattleRidePlayer::changeToWaitChildAtForwardPos() {
    ksys::act::ai::InlineParamPack params;
    const sead::Vector3f pos = getActor()->getMtx() * sead::Vector3f(0, 0, 15);
    params.addVec3(pos, "TargetPos", -1);
    changeChild("待機", &params);
}

// NON_MATCHING: pure codegen difference. The actor position is copied through different stack
// slots and the acquire-actor branch is laid out differently; the logic is identical.
void ZoraHeroRelicBattleRidePlayer::changeToHeadToRelicChild() {
    if (!isCurrentChild("遺物に向かう")) {
        if (mZoraHeroShowMsgUnit_a) {
            auto* base = *static_cast<uking::AITreeVariableBase**>(mZoraHeroShowMsgUnit_a);
            auto* unit = sead::DynamicCast<uking::ZoraHeroShowMsgUnit>(base);
            if (unit)
                uking::act::requestHeroRelicBattleMessage(&unit->mMessage, 0, false);
        }
    }

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos;
    ksys::act::ActorLinkConstDataAccess access;
    if (ksys::act::acquireActor(&mTargetLink, &access))
        pos = access.getActorMtx().getTranslation();
    else
        pos = getActor()->getMtx().getTranslation();

    params.addVec3(pos, "TargetPos", -1);
    changeChild("遺物に向かう", &params);
}

// NON_MATCHING: pure codegen difference. The target/pending link pointers are kept in a different
// set of callee-saved registers, so the stack frame size differs; the logic and values are
// identical.
void ZoraHeroRelicBattleRidePlayer::calc_() {
    if (mJumpRequested) {
        if (mZoraHeroShowMsgUnit_a) {
            auto* base = *static_cast<uking::AITreeVariableBase**>(mZoraHeroShowMsgUnit_a);
            auto* unit = sead::DynamicCast<uking::ZoraHeroShowMsgUnit>(base);
            if (unit)
                uking::act::requestHeroRelicBattleMessage(&unit->mMessage, 4, false);
        }
        mJumpRequested = false;
        changeChild("跳ねあげる", nullptr);
        return;
    }

    if ((mTargetLink.hasProc() || mPendingTargetLink.hasProc() || mCandidateTargetLink.hasProc()) &&
        !ksys::gdt::getFlag_Water_Relic_ChanceTime()) {
        mTargetLink.reset();
        mPendingTargetLink.reset();
        mCandidateTargetLink.reset();
    }

    if (mCandidateTargetLink.hasProc()) {
        if (!mTargetLink.hasProc())
            mTargetLink = mCandidateTargetLink;
        else if (!mPendingTargetLink.hasProc())
            mPendingTargetLink = mCandidateTargetLink;
        mCandidateTargetLink.reset();
    }

    ActionBase* child = getCurrentChild();
    if (!getActor()->getConnectedCalcChild()) {
        if (!isCurrentChild("跳ねあげる") || child->isFinished() || child->isFailed()) {
            setFailed();
            return;
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("遺物に向かう")) {
            adoptPendingTargetIfGroundLineClear(this);
            if (mTargetLink.hasProc())
                changeToHeadToRelicChild();
            else
                changeChild("滝つぼ待機", nullptr);
        } else {
            enterZoraHeroRelicCirclingState(this);
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("周回") || isCurrentChild("滝つぼ待機")) {
        if (mTargetLink.hasProc())
            changeToHeadToRelicChild();
        return;
    }

    if (!isCurrentChild("遺物に向かう"))
        return;
    if (mTargetLink.hasProc())
        return;
    enterZoraHeroRelicCirclingState(this);
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the vtable, and lays the message-type check out as the fall-through block instead of the
// receive block. Both are pure codegen differences.
bool ZoraHeroRelicBattleRidePlayer::handleMessage_(const ksys::Message& message) {
    if (!mTargetNotice.mReceived) {
        if (mTargetNotice.receive(message)) {
            updateCandidateTargetIfCloser(&mTargetNotice.getTargetLink());
            mTargetNotice.mReceived = false;
            mTargetNotice.mLink.reset();
            mTargetNotice.resetPayload();
            return true;
        }
    }

    if (message.getType().value == cJumpRequestMessageType) {
        mJumpRequested = true;
        return true;
    }

    return false;
}

// NON_MATCHING: pure codegen difference. Different register allocation and instruction scheduling
// of the distance computation and different stack slot assignment; the logic and values are
// identical.
void ZoraHeroRelicBattleRidePlayer::updateCandidateTargetIfCloser(ksys::act::BaseProcLink* target) {
    if (!target->hasProc())
        return;

    if (mTargetLink == *target || mPendingTargetLink == *target || mCandidateTargetLink == *target)
        return;

    sead::Vector3f targetPos;
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(target, &access);
    targetPos = access.getActorMtx().getTranslation();

    if (mCandidateTargetLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess candidateAccess;
        ksys::act::acquireActor(&mCandidateTargetLink, &candidateAccess);
        const sead::Vector3f candidatePos = candidateAccess.getActorMtx().getTranslation();
        const sead::Vector3f actorPos = getActor()->getMtx().getTranslation();

        const f32 dx_candidate = actorPos.x - candidatePos.x;
        const f32 dz_candidate = actorPos.z - candidatePos.z;
        const f32 candidate_dist = dx_candidate * dx_candidate + dz_candidate * dz_candidate;

        const f32 dx_target = actorPos.x - targetPos.x;
        const f32 dz_target = actorPos.z - targetPos.z;
        const f32 target_dist = dx_target * dx_target + dz_target * dz_target;

        targetPos.y = actorPos.y;
        if (candidate_dist <= target_dist)
            return;
    } else {
        targetPos.y = getActor()->getMtx().getTranslation().y;
    }

    if (isGroundLineToPosClear(this, targetPos))
        mCandidateTargetLink = *target;
}

// NON_MATCHING: pure codegen difference. The load of the pending target position's z component
// is scheduled one instruction earlier than in the original; the values and logic are identical.
void adoptPendingTargetIfGroundLineClear(ZoraHeroRelicBattleRidePlayer* ai) {
    if (ai->mPendingTargetLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess access;
        if (ksys::act::acquireActor(&ai->mPendingTargetLink, &access)) {
            sead::Vector3f pos = access.getActorMtx().getTranslation();
            pos.y = ai->getActor()->getMtx().getTranslation().y;
            if (isGroundLineToPosClear(ai, pos)) {
                ai->mTargetLink = ai->mPendingTargetLink;
                ai->mPendingTargetLink.reset();
                return;
            }
        }
    }

    ai->mTargetLink.reset();
    ai->mPendingTargetLink.reset();
}

void enterZoraHeroRelicCirclingState(ZoraHeroRelicBattleRidePlayer* ai) {
    if (!ksys::gdt::getFlag_Water_Relic_ChanceTime()) {
        if (ai->mZoraHeroShowMsgUnit_a) {
            auto* base = *static_cast<uking::AITreeVariableBase**>(ai->mZoraHeroShowMsgUnit_a);
            auto* unit = sead::DynamicCast<uking::ZoraHeroShowMsgUnit>(base);
            if (unit)
                uking::act::requestHeroRelicBattleMessage(&unit->mMessage, 1, false);
        }
    }

    ai->changeChild("周回", nullptr);
}

bool isGroundLineToPosClear(ZoraHeroRelicBattleRidePlayer* ai, const sead::Vector3f& pos) {
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.setGroundHit(ksys::phys::GroundHit::HitAll);

    query.setStartAndEnd(ai->getActor()->getMtx().getTranslation(), pos);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::FrontFace);
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

}  // namespace uking::ai
