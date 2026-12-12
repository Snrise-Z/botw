#include "Game/Actor/AI/aiWillBallOperated.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: clang merges the receiver's adjacent zero-initialisation stores into different
// 8-byte groups than the original did.
WillBallOperated::WillBallOperated(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the two receiver link reset addresses are recomputed instead of being kept in a
// saved register.
WillBallOperated::~WillBallOperated() = default;

bool WillBallOperated::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the resetPayload call is devirtualised to a direct call instead of going through
// the vtable.
void WillBallOperated::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitTime = static_cast<float>(*mWaitTime_d);
    mMessageReceiver.reset();
    mMessageReceiver.resetPayload();

    switch (*mCommand_d) {
    case 0:
        changeToStandby();
        break;
    case 2:
        changeToAttack();
        break;
    case 3:
        changeToParabolicAttack();
        break;
    case 5:
        changeToFallAttack();
        break;
    case 6:
        changeToLoseConsciousness();
        break;
    case 7:
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        changeChild("消滅");
        break;
    case 8:
        changeToOmen();
        break;

    default: {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const float dist = (*mBasePos_d - actor_pos).length();
        const bool should_warp = dist > *mWarpDist_s;

        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

        if (should_warp) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mBasePos_d, "TargetPos", -1);
            changeChild("ワープ", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mBasePos_d, "TargetPos", -1);
            changeChild("持ち上げ", &pack);
        }
        break;
    }
    }

    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
}

void WillBallOperated::leave_() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
}

void WillBallOperated::loadParams_() {
    getDynamicParam(&mWaitTime_d, "WaitTime");
    getDynamicParam(&mCommand_d, "Command");
    getDynamicParam(&mBasePos_d, "BasePos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mAttakedChangeDist_s, "AttakedChangeDist");
    getStaticParam(&mIsAttackedTimeAffect_s, "IsAttackedTimeAffect");
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToStandby() {
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("待機", &pack);
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToAttack() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addVec3(mMessageReceiver.mCenterPos, "CenterPos", -1);
    changeChild("攻撃", &pack);
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToParabolicAttack() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addVec3(mMessageReceiver.mAngle, "Angle", -1);
    pack.addVec3(mMessageReceiver.mCenterPos, "CenterPos", -1);
    changeChild("放物攻撃", &pack);
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToFallAttack() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("落下攻撃", &pack);
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToLoseConsciousness() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("意識途切れ", &pack);
}

// NON_MATCHING: the stack slots for the position temporary and the actor accessor are assigned
// in the opposite order.
void WillBallOperated::changeToOmen() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);

    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addInt(mMessageReceiver.mLevel, "Level", -1);
    changeChild("予兆", &pack);
}

}  // namespace uking::ai
