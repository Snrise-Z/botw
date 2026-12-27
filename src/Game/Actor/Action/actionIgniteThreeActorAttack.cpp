#include "Game/Actor/Action/actionIgniteThreeActorAttack.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadBitUtil.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

IgniteThreeActorAttack::IgniteThreeActorAttack(const InitArg& arg) : OnetimeStopASPlay(arg) {}

IgniteThreeActorAttack::~IgniteThreeActorAttack() = default;

void IgniteThreeActorAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
    mIgniteIndex = 0;
}

void IgniteThreeActorAttack::leave_() {
    OnetimeStopASPlay::leave_();
}

void IgniteThreeActorAttack::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
    getDynamicParam(&mIgniteHandle2_d, "IgniteHandle2");
    getDynamicParam(&mIgniteHandle3_d, "IgniteHandle3");
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mBaseNode_s, "BaseNode");
}

void IgniteThreeActorAttack::calc_() {
    OnetimeStopASPlay::calc_();
    auto* list = mActor->getASList();
    if (list && list->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot,
                                             0, true)) {
        initSpawnedActorTransforms();
        ++mIgniteIndex;
    }
}

// NON_MATCHING: Clang splits the combined bone key test, places the fallback after the bone
// lookup and uses separate address calculations when selecting the three handle slots.
void IgniteThreeActorAttack::initSpawnedActorTransforms() {
    auto* actor = mActor;
    if (!actor)
        return;
    auto* model = actor->getModel();
    if (!model)
        return;

    sead::Matrix34f mtx;
    if (!mBaseNode_s.isEmpty()) {
        const auto key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mBaseNode_s));
        if (key.isValid()) {
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&mtx,
                                                                                    key.bone_index);
        } else {
            mtx = actor->getMtx();
        }
    } else {
        mtx = actor->getMtx();
    }

    const sead::Matrix33f base_rotation(mtx);
    sead::Vector3f pos = *mIgniteOffset_s;
    pos.mul(mtx);
    sead::Matrix33f rotation;
    rotation.makeR(*mIgniteRotate_s);
    rotation.setMul(base_rotation, rotation);

    // The launch direction is the original X axis, before applying IgniteRotate.
    sead::Vector3f velocity;
    mtx.getBase(velocity, 0);
    velocity.normalize();
    velocity *= *mIgniteSpeed_s;
    sead::Vector3f angular_velocity = *mIgniteRotSpeed_s;
    angular_velocity.rotate(base_rotation);

    ksys::act::BaseProcHandle** handle;
    switch (mIgniteIndex) {
    case 0:
        handle = mIgniteHandle_d;
        break;
    case 1:
        handle = mIgniteHandle2_d;
        break;
    case 2:
        handle = mIgniteHandle3_d;
        break;
    default:
        return;
    }
    if (handle && *handle) {
        uking::ai::initCreatedActorTransformAndVelocity(*handle, actor, &pos, &rotation, &velocity,
                                                        &angular_velocity);
    }
}

}  // namespace uking::action
