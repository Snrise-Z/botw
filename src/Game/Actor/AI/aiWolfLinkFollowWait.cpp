#include "Game/Actor/AI/aiWolfLinkFollowWait.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

WolfLinkFollowWait::WolfLinkFollowWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkFollowWait::~WolfLinkFollowWait() = default;

bool WolfLinkFollowWait::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

void WolfLinkFollowWait::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("待機");
}

// NON_MATCHING: codegen only. The components of the actor's translation vector end up in
// different floating-point registers, and one of the squared direction components and the last
// store of the target position are scheduled at slightly different points. The values that are
// computed and stored, the calls and the control flow are identical.
void WolfLinkFollowWait::calc_() {
    if (isFailed())
        return;

    if (isCurrentChild("待機")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor)) {
            setFailed();
            return;
        }

        // Bit 4 of Wolf Link's flags is set while the attention system is pointing at it, so
        // Wolf Link only turns towards the player it is currently attending to.
        if (!mWolfLink->mFlags.isOnBit(4))
            return;

        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f front_dir = mtx.getBase(2);
        const sead::Vector3f actor_pos = mtx.getTranslation();

        sead::Vector3f target_pos;
        accessor.getActorMtx().getTranslation(target_pos);

        // Direction from Wolf Link towards the player.
        sead::Vector3f dir = target_pos - actor_pos;
        dir.normalize();

        // Turn towards the player once it is far enough away and Wolf Link is not facing it.
        if (ksys::util::sqXZDistance(target_pos, actor_pos) >= 9.0f) {
            const f32 dot = front_dir.dot(dir);
            const sead::Vector3f cross = front_dir.cross(dir);
            const f32 angle = sead::Mathf::atan2(cross.length(), dot);
            if (angle > *mLockonTurnThreshold_s) {
                // Aim slightly ahead of the player so Wolf Link keeps turning while it moves.
                target_pos += ksys::act::acc::getVelocity(accessor) * 15.0f;
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(target_pos, "TargetPos", -1);
                changeChild("回転", &pack);
                return;
            }
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("待機");
}

void WolfLinkFollowWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WolfLinkFollowWait::loadParams_() {
    getStaticParam(&mTurnThreshold_s, "TurnThreshold");
    getStaticParam(&mLockonTurnThreshold_s, "LockonTurnThreshold");
}

}  // namespace uking::ai
