#include "Game/Actor/Action/actionArrowShootMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

// NON_MATCHING: the compiler schedules the zero-initialisation of the second accessor before the
// first acquire call and picks the opposite stack slots; the calls and values are identical.
bool isActorLinkValidArrowHitTarget(ksys::act::Actor*, ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess actor_accessor;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    actor_accessor.acquireActor(accessor);

    if (!uking::ai::linkHasAtkWithAttackInfoMaybe(actor_accessor))
        return false;

    if (uking::act::isTgtBodyGroupInactiveMaybe(actor_accessor, true))
        return false;

    return !uking::act::hasNoDamageReactionEffectForArrowMaybe(actor_accessor);
}

ArrowShootMove::ArrowShootMove(const InitArg& arg) : ksys::act::ai::Action(arg) {
    _14a = 0;
    _148 = 0;
    _144 = 0;
}

void ArrowShootMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ArrowShootMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void ArrowShootMove::loadParams_() {
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mFirstSpeed_d, "FirstSpeed");
    getDynamicParam(&mAccel_d, "Accel");
    getDynamicParam(&mAimSpeed_d, "AimSpeed");
    getDynamicParam(&mFallAccel_d, "FallAccel");
    getDynamicParam(&mFallAimSpeed_d, "FallAimSpeed");
    getDynamicParam(&mGravity_d, "Gravity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAtPoint_d, "AtPoint");
    getDynamicParam(&mAtRange_d, "AtRange");
    getDynamicParam(&mAtImpulse_d, "AtImpulse");
    getDynamicParam(&mAtImpact_d, "AtImpact");
    getDynamicParam(&mRelativeVel_d, "RelativeVel");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getStaticParam(&mFallSpeedRatioByRange_s, "FallSpeedRatioByRange");
    getDynamicParam(&mAtMinDamage_d, "AtMinDamage");
}

void ArrowShootMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
