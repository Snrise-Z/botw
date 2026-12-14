#include "Game/Actor/AI/aiRemainsWindBatteryAttack.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actBeamBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

RemainsWindBatteryAttack::RemainsWindBatteryAttack(const InitArg& arg)
    : GuardianCommonBeamAttack(arg) {}

RemainsWindBatteryAttack::~RemainsWindBatteryAttack() {
    for (s32 i = 0; i < mBeamProcLinks.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mBeamProcLinks[i], &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool RemainsWindBatteryAttack::init_(sead::Heap* heap) {
    if (!GuardianCommonBeamAttack::init_(heap))
        return false;

    ksys::act::Actor* const actor = mActor;

    ksys::act::InstParamPack params;
    ksys::act::ActorCreator::setCreatePriorityState1(params, actor);

    for (s32 i = 0; i < mBeamProcLinks.size(); ++i) {
        auto* created = ksys::act::ActorCreator::instance()->createActor(
            "GuardianBeam_RemainsWind", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &params, true, false);
        if (!created)
            continue;

        if (sead::IsDerivedFrom<uking::act::BeamBase>(created)) {
            auto* beam = static_cast<uking::act::BeamBase*>(created);
            beam->setOwnerAndCollisionGroup(actor);
            beam->setSourceActorAndBone(actor, "Head");
        }

        mBeamProcLinks[i].acquire(created, false);
    }

    if (auto* model = actor->getModel())
        mBoneHandle.search(model, "Head");

    return true;
}

void RemainsWindBatteryAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianCommonBeamAttack::enter_(params);
    changeChild("待機", nullptr);
}

void RemainsWindBatteryAttack::leave_() {
    GuardianCommonBeamAttack::leave_();
}

void RemainsWindBatteryAttack::calc_() {
    GuardianCommonBeamAttack::calc_();

    // The original evaluates this actor/map-object sanity check and discards its result (which
    // of the map object's flags is tested is therefore not observable).
    static_cast<void>(mActor->getAiInhibitor() ||
                      (mActor->getMapObject() && mActor->getMapObject()->getFlags0().isOn(
                                                     ksys::map::Object::Flag0::ActorSpawned)));

    ActionBase* child = getCurrentChild();
    // The original evaluates the charge check here and discards its result.
    static_cast<void>(isCurrentChild("チャージ"));
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished()) {
            if (isCurrentChild("待機")) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("照準準備", &pack);
            } else if (isCurrentChild("照準準備")) {
                changeToAimState(this, false);
            } else if (isCurrentChild("照準")) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("チャージ", &pack);
            } else if (isCurrentChild("チャージ")) {
                if (aimBeamAtTarget())
                    changeChild("発射", nullptr);
                else
                    changeChild("待機", nullptr);
            } else if (isCurrentChild("発射")) {
                changeToAimState(this, false);
            } else {
                changeChild("待機", nullptr);
            }
        } else {
            changeChild("待機", nullptr);
        }
    } else if (isCurrentChild("照準") || isCurrentChild("照準準備")) {
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

void RemainsWindBatteryAttack::loadParams_() {
    GuardianCommonBeamAttack::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

s32 RemainsWindBatteryAttack::findFirstSleepingLinkIndex() {
    for (s32 i = 0; i < mBeamProcLinks.size(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mBeamProcLinks[i], &accessor);
        const bool is_sleep = accessor.isStateSleep();
        if (is_sleep)
            return i;
    }
    return -1;
}

// NON_MATCHING: this build pairs the two adjacent component stores of the origin and fallback
// vectors into a single store while the original keeps them separate, and consequently schedules
// the component loads differently. The values stored are identical.
bool RemainsWindBatteryAttack::aimBeamAtTarget() {
    const s32 index = findFirstSleepingLinkIndex();
    if (index < 0)
        return false;

    const gsys::BoneAccessKey& key = mBoneHandle.getKey();

    sead::Vector3f origin;
    if (key.isValid()) {
        sead::Matrix34f bone_mtx;
        mActor->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &bone_mtx, key.bone_index);
        origin = bone_mtx.getTranslation();
    } else {
        origin = mActor->getMtx().getTranslation();
    }

    sead::Vector3f dir = *mTargetPos_d - origin;
    const f32 dist = dir.normalize();
    if (!(dist > 0.0f))
        dir = mActor->getMtx().getBase(0);

    sead::Matrix34f mtx;
    ksys::util::makeDirMtx(mtx, dir, sead::Vector3f::ey, origin, false);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mBeamProcLinks[index], &accessor);
    const bool result = accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
    uking::act::setBeamLength(dist, accessor);
    return result;
}

}  // namespace uking::ai
