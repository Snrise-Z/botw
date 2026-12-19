#include "Game/Actor/AI/aiGuardianMiniBeamAttackMove.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadBitUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMini.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

GuardianMiniBeamAttackMove::GuardianMiniBeamAttackMove(const InitArg& arg) : Ai(arg) {}

GuardianMiniBeamAttackMove::~GuardianMiniBeamAttackMove() = default;

void GuardianMiniBeamAttackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    initBeamAnglesAndChangeToMoveChild();
}

void GuardianMiniBeamAttackMove::leave_() {
    mAttackActorHandle.deleteProc();
    clearBoneControlLookAnglesMaybe(mActor);
}

bool GuardianMiniBeamAttackMove::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void GuardianMiniBeamAttackMove::initBeamAnglesAndChangeToMoveChild() {
    mMoveTimer.reset(static_cast<f32>(*mMoveTime_s));
    mAttackTimer.reset(static_cast<f32>(*mAttackInterval_s));

    requestCreateAttackActor();
    mNeckAngle = getBoneControlTotalOffsetAngleLRMaybe(mActor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &params);
}

void GuardianMiniBeamAttackMove::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    mMoveTimer.update();
    if (mMoveTimer.value <= 1.1920929e-07f) {
        updateNeckAngle();
        setFinished();
        return;
    }

    if (updateAttackActorAndCheckReady())
        launchAttackActor();

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    updateNeckAngle();
}

// NON_MATCHING: codegen only - the compiler allocates different stack slots to the bone matrix
// and the two direction vectors, evaluates the two bone-key validity tests in the opposite order
// and narrows the model-unit index with a different sign extension; the values and control flow
// are identical.
void GuardianMiniBeamAttackMove::updateNeckAngle() {
    auto* actor = mActor;
    if (actor == nullptr)
        return;

    auto* model = actor->getModel();
    if (model == nullptr)
        return;

    sead::Vector3f target_dir = *mTargetPos_d;
    target_dir.y = 0.0f;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    target_dir.x -= actor_pos.x;
    target_dir.z -= actor_pos.z;
    target_dir.normalize();

    const gsys::BoneAccessKey neck_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone("Neck"));
    if (!neck_key.isValid())
        return;

    sead::Matrix34f neck_mtx;
    model->getUnits()[neck_key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
        &neck_mtx, neck_key.bone_index);

    sead::Vector3f bone_dir = neck_mtx.getBase(2);
    bone_dir.y = 0.0f;
    bone_dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, bone_dir, target_dir, sead::Vector3f::ey);

    angle *= axis.y;
    angle = sead::Mathf::roundAngle(angle);
    angle = -angle;

    ksys::VFR::lerp(&mNeckAngle, angle, 0.15f, 0.20943952f, 0.017453292f);
    setBoneControlLookAnglesMaybe(actor, mNeckAngle, 0.0f);
}

// NON_MATCHING: codegen only - the compiler stores the `false` result before the timer reset
// stores instead of after, and encodes the timer comparison with an equivalent but different
// branch condition; the values and control flow are identical.
bool GuardianMiniBeamAttackMove::updateAttackActorAndCheckReady() {
    if (*mAttackInterval_s < 0)
        return false;

    if (mAttackTimer.value <= 1.1920929e-07f) {
        // The timer has not started yet, so there is nothing to advance.
    } else {
        mAttackTimer.update();
    }

    if (mAttackActorHandle.hasProcCreationFailed()) {
        mAttackActorHandle.deleteProcIfFailed();
        return false;
    }

    if (mAttackActorHandle.isAllocatedOrFailed()) {
        if (!mAttackActorHandle.isProcReady())
            return false;
        return mAttackTimer.value <= 1.1920929e-07f;
    }

    requestCreateAttackActor();
    mAttackTimer.reset(static_cast<f32>(*mAttackInterval_s));
    return false;
}

// NON_MATCHING: codegen only - register allocation and evaluation order differ (the compiler
// keeps this/actor/model in different registers and arranges several loads differently); the
// values and control flow are identical.
void GuardianMiniBeamAttackMove::launchAttackActor() {
    if (sead::DynamicCast<ksys::act::Actor>(mAttackActorHandle.getProc()) == nullptr)
        return;

    auto* actor = mActor;
    auto* model = actor->getModel();
    if (model == nullptr)
        return;

    sead::Matrix34f base_mtx;
    if (!mBaseNode_s.isEmpty()) {
        const gsys::BoneAccessKey key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mBaseNode_s));
        if (key.isValid()) {
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&base_mtx,
                                                                                    key.bone_index);
        } else {
            base_mtx = actor->getMtx();
        }
    } else {
        base_mtx = actor->getMtx();
    }

    const sead::Vector3f launch_pos = base_mtx.getTranslation() + actor->getVelocity();

    sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    target_pos.x = actor_pos.x + (target_pos.x - actor_pos.x) * *mTargetDistOffset_s;
    target_pos.z = actor_pos.z + (target_pos.z - actor_pos.z) * *mTargetDistOffset_s;

    sead::Vector3f velocity = target_pos - launch_pos;
    velocity.normalize();
    velocity *= *mBeamSpeed_s;

    sead::Vector3f launch_dir = velocity;
    launch_dir.normalize();

    sead::Matrix33f rot;
    ksys::util::makeDirMtx(rot, launch_dir, sead::Vector3f::ey, false);

    initCreatedActorTransformAndVelocity(&mAttackActorHandle, actor, &launch_pos, &rot, &velocity,
                                         nullptr);

    ksys::xlink::xlinkSearchAndEmit(actor, "Launch_Small", ksys::xlink::SearchType::Both, nullptr);
}

// NON_MATCHING: codegen only - the original build inlines the BaseProcHeapMgr::getHeap getter
// when requesting the actor while this build emits a call to it, which also changes which
// argument registers hold the create arguments; the values passed are identical.
void GuardianMiniBeamAttackMove::requestCreateAttackActor() {
    auto* actor = mActor;
    if (actor == nullptr)
        return;

    ksys::act::InstParamPack pack;
    pack->addPosition(actor->getMtx().getTranslation());

    pack->add(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref(), "AttackPower");
    pack->add(3.0f, "ScaleTime");
    pack->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");

    ksys::act::ActorCreator::addScale(pack, 1.0f);

    sead::SafeString actor_name;
    const auto* gparam = mActor->getParam()->getRes().mGParamList;
    if (gparam != nullptr) {
        const auto* guardian_mini = gparam->get<ksys::res::GParamListObjType::GuardianMini>();
        if (guardian_mini != nullptr)
            actor_name = guardian_mini->mBeamName.ref();
    }

    ksys::act::ActorCreator::instance()->requestCreateActor(
        actor_name.cstr(), ksys::act::BaseProcHeapMgr::instance()->getHeap(), &mAttackActorHandle,
        &pack, nullptr, 1);
}

void GuardianMiniBeamAttackMove::loadParams_() {
    getStaticParam(&mMoveTime_s, "MoveTime");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mBeamSpeed_s, "BeamSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTargetDistOffset_s, "TargetDistOffset");
}

}  // namespace uking::ai
