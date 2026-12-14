#include "Game/Actor/AI/aiGuardianMiniOnNoNavMesh.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GuardianMiniOnNoNavMesh::GuardianMiniOnNoNavMesh(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GuardianMiniOnNoNavMesh::~GuardianMiniOnNoNavMesh() = default;

void GuardianMiniOnNoNavMesh::enter_(ksys::act::ai::InlineParamPack* params) {
    mIceMakerProcLink.reset();
    mState.setDirect(0);

    if (findIceMakerBlockBelow())
        mTimer.reset(*mChangeToIceTimer_s);

    changeChild("ナビメッシュなし", params);
}

void GuardianMiniOnNoNavMesh::leave_() {
    mIceMakerProcLink.reset();
}

// NON_MATCHING: pure codegen difference. Register allocation and instruction scheduling around the
// matrix-vector product and the loop tail differ; the computed values, calls and branches are
// identical.
bool GuardianMiniOnNoNavMesh::findIceMakerBlockBelow() {
    auto* actor = getActor();
    if (!actor || !isAnnihilateDungeonEnemy(actor))
        return false;

    for (s32 i = 0; i < 5; ++i) {
        sead::Vector3f dir;
        switch (i) {
        case 1:
            dir = sead::Vector3f::ez;
            break;
        case 2:
            dir = -sead::Vector3f::ez;
            break;
        case 3:
            dir = sead::Vector3f::ex;
            break;
        case 4:
            dir = -sead::Vector3f::ex;
            break;
        default:
            dir = sead::Vector3f::zero;
            break;
        }

        sead::Matrix33f rot(actor->getMtx());
        rot.transpose();
        sead::Vector3f pos = rot * dir;
        pos += actor->getMtx().getTranslation();

        sead::Vector3f start = pos;
        start.y += 1.0f;
        sead::Vector3f end = pos;
        end.y -= 5.0f;

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setStartAndEnd(start, end);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            auto* body = query.getHitRigidBody();
            if (body) {
                if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag())) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    tag->acquireActor(&accessor);
                    if (accessor.hasTag(0xF42C303)) {
                        accessor.linkAcquire(&mIceMakerProcLink);
                        break;
                    }
                }
            }
        }
    }

    return mIceMakerProcLink.hasProc();
}

// NON_MATCHING: pure codegen difference. The floating-point comparison that guards the timer
// update is encoded with a different condition code, and the message type argument is given a
// different stack slot; the behaviour and every call are identical.
void GuardianMiniOnNoNavMesh::calc_() {
    if (mTimer.value > sead::Mathf::epsilon())
        mTimer.update();

    if (isCurrentChild("ナビメッシュなし") && getCurrentChild()->isChangeable() &&
        mTimer.value <= sead::Mathf::epsilon() && mIceMakerProcLink.hasProc()) {
        changeToOnIceMakerChild();
    } else {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (isCurrentChild("アイスメーカー上") && mIceMakerProcLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mIceMakerProcLink, &accessor);
                sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                                 nullptr);
                mIceMakerProcLink.reset();
            }

            if (getCurrentChild()->isFinished())
                setFinished();
            else
                setFailed();
            return;
        }
    }

    if (isCurrentChild("アイスメーカー上"))
        updateLandingStateAndNotify();
}

void GuardianMiniOnNoNavMesh::changeToOnIceMakerChild() {
    mState.set(State::AscendStarted);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("アイスメーカー上", &params);
}

// NON_MATCHING: pure codegen difference. The message type argument is given a different stack slot;
// the behaviour and every call are identical.
void GuardianMiniOnNoNavMesh::updateLandingStateAndNotify() {
    if (mState.isOn(State::AscendStarted)) {
        if (!uking::act::isBgGroundHit(getActor(), false)) {
            mState.reset(State::AscendStarted);
            mState.reset(State::Airborne);
            mState.set(State::Airborne);
        }
        return;
    }

    if (mState.isOff(State::Airborne))
        return;

    if (!uking::act::isBgGroundHit(getActor(), false))
        return;

    mState.reset(State::Airborne);
    mState.reset(State::Landed);
    mState.set(State::Landed);

    if (!mIceMakerProcLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mIceMakerProcLink, &accessor);
    sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004), nullptr);
    mIceMakerProcLink.reset();
}

void GuardianMiniOnNoNavMesh::loadParams_() {
    getStaticParam(&mChangeToIceTimer_s, "ChangeToIceTimer");
}

}  // namespace uking::ai
