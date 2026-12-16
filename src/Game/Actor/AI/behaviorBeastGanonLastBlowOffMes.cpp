#include "Game/Actor/AI/behaviorBeastGanonLastBlowOffMes.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::behavior {

BeastGanonLastBlowOffMes::BeastGanonLastBlowOffMes(const InitArg& arg)
    : SimpleAtvUnitOpenDlgRnd3(arg) {}

BeastGanonLastBlowOffMes::~BeastGanonLastBlowOffMes() = default;

bool BeastGanonLastBlowOffMes::init_(sead::Heap* heap) {
    if (!SimpleAtvUnitOpenDlgRnd3::init_(heap))
        return false;

    mBoneHandle.search(mActor->getModel(), mXZBaseNode);
    return true;
}

void BeastGanonLastBlowOffMes::enter() {
    SimpleAtvUnitOpenDlgRnd3::enter();
}

void BeastGanonLastBlowOffMes::calc() {
    SimpleAtvUnitOpenDlgRnd3::calc();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
    if (uking::act::PlayerBase::isGroundForEvent(accessor) && mIsDialogOpen)
        startDialogTimer();
}

void BeastGanonLastBlowOffMes::leave() {
    SimpleAtvUnitOpenDlgRnd3::leave();
}

void BeastGanonLastBlowOffMes::loadParams() {
    SimpleAtvUnitOpenDlgRnd3::loadParams();
    getS32(&mDistXZ_s, "DistXZ");
    getF32(&mSubsY_s, "SubsY");
    getF32(&mFrontAngle_s, "FrontAngle");
    getString(&mXZBaseNode, "XZBaseNode");
}

// NON_MATCHING: the front-cone direction is normalised with a different register allocation (the
// original round-trips the components through integer temporaries) and the final comparison uses
// an equivalent floating-point condition; the computed values are identical.
bool BeastGanonLastBlowOffMes::shouldSuppressDialog() {
    if (!uking::act::isSlowTimeMaybe())
        return true;

    if (mActor->getASList()->invokeSequenceCallback(2, nullptr, 2, 0, &ksys::as::isEntryState, 0,
                                                    true))
        return true;

    const sead::SafeString& current = mActor->getASList()->getCurrentASName(2, 0);
    if (current != "WeakPointLastOn")
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);

    const sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    const f32 subs_y = *mSubsY_s;
    if (subs_y >= 0.0f && player_pos.y - actor_pos.y < subs_y)
        return true;

    sead::Vector3f ref_pos = actor_pos;
    if (!mXZBaseNode.isEmpty()) {
        const gsys::BoneAccessKey& key = mBoneHandle.getKey();
        sead::Matrix34f bone_mtx;
        mActor->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &bone_mtx, key.bone_index);
        ref_pos.x = bone_mtx.m[0][3];
        ref_pos.z = bone_mtx.m[2][3];
    }

    sead::Vector3f to_player{player_pos.x - ref_pos.x, 0.0f, player_pos.z - ref_pos.z};
    const f32 dist = to_player.normalize();

    if (*mDistXZ_s >= 0 && dist > static_cast<f32>(*mDistXZ_s))
        return true;

    sead::Vector3f forward = mActor->getMtx().getBase(2);
    forward.y = 0.0f;
    forward.normalize();

    return to_player.dot(forward) < sead::Mathf::cos(*mFrontAngle_s);
}

}  // namespace uking::behavior
