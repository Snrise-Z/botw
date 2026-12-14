#include "Game/Actor/Action/actionGanonThrowFireBall.h"

#include <prim/seadBitUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

GanonThrowFireBall::GanonThrowFireBall(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonThrowFireBall::~GanonThrowFireBall() = default;

bool GanonThrowFireBall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GanonThrowFireBall::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    placePartsActorAtWeaponL(0);
}

void GanonThrowFireBall::leave_() {
    ksys::act::ai::Action::leave_();
}

void GanonThrowFireBall::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mBallAppearOffset_s, "BallAppearOffset");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

// Assembles a parts actor at the "Weapon_L" bone of the actor's model and spawns the ball there.
// NON_MATCHING: the bone position and the spawn offset are kept in callee-saved floating-point
// registers across the parts-actor calls by the original, while ours reloads part of them from the
// stack and schedules the additions later. The calls and the resulting matrix are identical.
void GanonThrowFireBall::placePartsActorAtWeaponL(s32 index) {
    // The original builds this matrix even though its result is not read afterwards.
    sead::Matrix34f dir_mtx;
    ksys::util::makeDirMtx(dir_mtx, sead::Vector3f::ez, sead::Vector3f::ey, sead::Vector3f::zero,
                           false);

    const gsys::BoneAccessKey bone_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(mActor->getModel()->searchBone("Weapon_L"));
    gsys::ModelUnit* unit = mActor->getModel()->getUnits()[bone_key.model_unit_index]->mModelUnit;

    sead::Matrix34f bone_mtx;
    unit->getBoneWorldMatrix(&bone_mtx, bone_key.bone_index);
    const sead::Vector3f bone_pos = bone_mtx.getTranslation();

    sead::Vector3f spawn_offset;
    getBallSpawnOffset(&spawn_offset, index);

    const sead::Vector3f scale(*mFireBallScale_s, *mFireBallScale_s, *mFireBallScale_s);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto& parts = enemy->getPartsActorList();
    if (!ksys::act::getActorPartsActor(&parts, getBallActorName(index)).hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(&parts, getBallActorName(index)),
                            &accessor);
    accessor.setThisActorAsChild(mActor, false);

    sead::Matrix34f mtx = enemy->getMtx();
    mtx.setTranslation(bone_pos.x + spawn_offset.x, bone_pos.y + spawn_offset.y,
                       bone_pos.z + spawn_offset.z);
    accessor.setProperties(mtx, nullptr, nullptr, &scale, false, 3, -1);
}

void GanonThrowFireBall::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 71, nullptr, 0, 0))
        throwBall(0);

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: the MessageType temporary for the sent message is placed in a different stack
// slot; everything else is identical.
void GanonThrowFireBall::throwBall(s32 index) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& name = getBallActorName(index);
    auto& link = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), name);
    if (!link.hasProc())
        return;

    mTargetPos = *mTargetPos_d;
    mTargetActor = *mTargetActor_d;
    mInitVelocity = *mInitVelocity_s;
    mBallActorName.clear();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x0800003A),
                             &mTargetPos, true);
}

const sead::SafeString& GanonThrowFireBall::getBallActorName(s32) const {
    return mThrowPartsName_d;
}

void GanonThrowFireBall::getBallSpawnOffset(sead::Vector3f* out, s32) const {
    out->x = 0.0f;
    out->y = *mBallAppearOffset_s;
    out->z = 0.0f;
}

bool GanonThrowFireBall::isFinished() const {
    return const_cast<GanonThrowFireBall*>(this)->isFinishedAS(0, 0);
}

}  // namespace uking::action
