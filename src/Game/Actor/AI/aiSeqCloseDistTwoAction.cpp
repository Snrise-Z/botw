#include "Game/Actor/AI/aiSeqCloseDistTwoAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SeqCloseDistTwoAction::SeqCloseDistTwoAction(const InitArg& arg) : SeqTwoAction(arg) {}

SeqCloseDistTwoAction::~SeqCloseDistTwoAction() = default;

void SeqCloseDistTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);
    mIsClose = false;
}

void SeqCloseDistTwoAction::calc_() {
    auto* actor = mActor;
    if (actor) {
        const f32 target_x = mTargetPos_d->x;
        const f32 target_z = mTargetPos_d->z;
        const f32 actor_x = actor->getMtx().m[0][3];
        const f32 actor_z = actor->getMtx().m[2][3];
        const f32 dx = target_x - actor_x;
        const f32 dz = target_z - actor_z;
        const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

        if (dist <= *mCloseDist_s + uking::act::getWeaponAttackRange(actor, *mWeaponIdx_s))
            mIsClose = true;
    }

    SeqTwoAction::calc_();
}

void SeqCloseDistTwoAction::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SeqCloseDistTwoAction::shouldChangeToSecondAction() const {
    if (!mIsClose)
        return false;
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
