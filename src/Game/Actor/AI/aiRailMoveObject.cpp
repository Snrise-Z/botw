#include "Game/Actor/AI/aiRailMoveObject.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

RailMoveObject::RailMoveObject(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RailMoveObject::~RailMoveObject() = default;

bool RailMoveObject::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RailMoveObject::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    mRail = getRail();
    if (mRail) {
        mDir = 0;
        mNumPoints = mRail->getNumPoints();
    }

    activateAtkBody();

    mCurPos = 0.0f;

    // The object only stops if it has no rail, or if it is linked to a basic signal that is off;
    // objects without a basic signal link always move.
    if (!mRail || (!actor->checkBasicSig() && actor->hasPlacementLinkForBasicSig())) {
        if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_Off_s))
            changeAS(mASKeyName_Off_s.cstr(), true, 0, 0);

        changeToStop();
        return;
    }

    if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_On_s))
        changeAS(mASKeyName_On_s.cstr(), true, 0, 0);

    mTargetPos = mCurPos + 1.0f;
    changeToMove();
}

bool RailMoveObject::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::Ai::reenter_(other, true))
        return false;

    auto* other_object = static_cast<RailMoveObject*>(sead::DynamicCast<ksys::act::ai::Ai>(other));
    if (!other_object)
        return false;

    mRail = other_object->mRail;
    mNumPoints = other_object->mNumPoints;
    mCurPos = other_object->mCurPos;
    mTargetPos = other_object->mTargetPos;
    mDir = other_object->mDir;

    return true;
}

void RailMoveObject::calc_() {
    updateAtkBodyTransform();

    auto* actor = mActor;
    auto* child = getCurrentChild();

    if (!mRail)
        return;

    if (actor->hasPlacementLinkForBasicSig()) {
        if (!actor->checkBasicSig()) {
            if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_Off_s))
                changeAS(mASKeyName_Off_s.cstr(), true, 0, 0);

            if (isCurrentChild("移動")) {
                updateCurrentPointPosFromActorPos();
                changeToStop();
            }
            return;
        }

        if (auto* as_list = actor->getASList(); as_list && as_list->hasAS(mASKeyName_On_s))
            changeAS(mASKeyName_On_s.cstr(), true, 0, 0);
    }

    if (isCurrentChild("停止") && child->isChangeable()) {
        advanceTargetPoint();
        changeToMove();
        return;
    }

    if (child->isFinished()) {
        mCurPos = mTargetPos;
        changeToStop();
    }
}

void RailMoveObject::advanceTargetPoint() {
    // Once the object has reached its target point exactly, move on to the next point in the
    // direction of travel and keep both positions within the rail.
    if (sead::Mathf::abs(mCurPos - static_cast<f32>(static_cast<s32>(mCurPos))) <= 0.0f) {
        const f32 target = mTargetPos;
        mCurPos = target;
        if (mDir == 0)
            mTargetPos = target + 1.0f;
        else if (mDir == 1)
            mTargetPos = target - 1.0f;

        const f32 max = static_cast<f32>(mNumPoints - 1);
        mCurPos = sead::Mathf::clamp(mCurPos, 0.0f, max);
        mTargetPos = sead::Mathf::clamp(mTargetPos, 0.0f, max);
    }

    // Reverse the direction of travel at the last point, or wrap around to the first point if the
    // rail is closed.
    const s32 last = mNumPoints - 1;
    if (last == static_cast<s32>(mCurPos) &&
        sead::Mathf::abs(mCurPos - static_cast<f32>(last)) <= 0.0f) {
        if (mRail) {
            if (mRail->isClosed()) {
                mDir = 0;
                mTargetPos = 0.0f;
                return;
            }

            mDir = 1;
            mTargetPos = mCurPos - 1.0f;
            return;
        }
    }

    // Reverse the direction of travel at the first point as well.
    if (static_cast<s32>(mCurPos) != 0)
        return;
    if (!(sead::Mathf::abs(mCurPos) <= 0.0f))
        return;
    if (mDir != 1)
        return;

    mDir = 0;
    mCurPos = 0.0f;
    mTargetPos = 1.0f;
}

void RailMoveObject::updateCurrentPointPosFromActorPos() {
    if (!mRail)
        return;

    auto* actor = mActor;

    // The point the object is travelling from: the next higher point when moving towards
    // decreasing progress, the next lower point otherwise.
    f32 index = 0.0f;
    if (mDir == 1)
        index = sead::Mathf::ceil(mCurPos);
    else if (mDir == 0)
        index = sead::Mathf::floor(mCurPos);

    const sead::Vector3f start = mRail->calcTranslate(index);
    const sead::Vector3f target = mRail->calcTranslate(mTargetPos);

    const f32 segment_len = (target - start).length();

    sead::Vector3f pos = actor->getMtx().getTranslation();
    if (actor->getFieldBodyGroup()) {
        if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr()) {
            sead::Matrix34f mtx;
            mtx.makeT(pos);
            pos = sc_mgr->getInvTransformedMatrix(actor->getFieldBodyGroup(), mtx).getTranslation();
        }
    }

    const f32 ratio = sead::Mathf::clamp((pos - start).length() / segment_len, 0.0f, 1.0f);

    if (mDir == 0)
        index += ratio;
    else if (mDir == 1)
        index -= ratio;

    mCurPos = index;
}

void RailMoveObject::leave_() {
    ksys::act::ai::Ai::leave_();
}

ksys::map::Rail* RailMoveObject::getRail() {
    return mActor->getRail(0);
}

void RailMoveObject::activateAtkBody() {
    auto* actor = mActor;

    auto* body = actor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "AtkBody");
    if (!body)
        return;

    if (!body->isAddedToWorld())
        body->setTransform(actor->getMtx());

    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 1, 0xc, attack->mPower.ref(), attack->mImpulse.ref(), 0, 1, -1,
                            false, 1, -1);

    uking::act::addAttackRigidBodyToWorld(body, nullptr);
}

void RailMoveObject::updateAtkBodyTransform() {
    auto* actor = mActor;

    auto* body = actor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "AtkBody");
    if (!body)
        return;

    if (body->isAddedToWorld())
        body->changePositionAndRotation(actor->getMtx(), sead::Mathf::epsilon());
    else
        body->setTransform(actor->getMtx());
}

void RailMoveObject::changeToStop() {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    f32 wait_time = 0.0f;
    if (mRail) {
        mRail->calcTranslate(&pos, mCurPos);
        wait_time = mRail->getPointWaitFrame(static_cast<s32>(mCurPos));
    }

    pack.addFloat(wait_time, "DynStopTime", -1);
    pack.addVec3(pos, "DynStopPos", -1);
    changeChild("停止", &pack);
}

void RailMoveObject::changeToMove() {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f start = sead::Vector3f::zero;
    sead::Vector3f target = sead::Vector3f::zero;
    if (mRail) {
        start = mRail->calcTranslate(mCurPos);
        target = mRail->calcTranslate(mTargetPos);
    }

    pack.addVec3(start, "DynStartPos", -1);
    pack.addVec3(target, "DynTargetPos", -1);
    changeChild("移動", &pack);
}

void RailMoveObject::applyParams() {
    mRail = getRail();
    if (mRail) {
        mDir = 0;
        mNumPoints = mRail->getNumPoints();
    }
}

void RailMoveObject::loadParams_() {
    getStaticParam(&mASKeyName_On_s, "ASKeyName_On");
    getStaticParam(&mASKeyName_Off_s, "ASKeyName_Off");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

}  // namespace uking::ai
