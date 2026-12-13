#include "Game/Actor/AI/aiWillBallOperated.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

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

// NON_MATCHING: the temporary for the parameter key is given a different stack slot and the
// address of the first static parameter is not hoisted out of the loop body, so one fewer
// callee-saved register is needed; a register/stack allocation difference only.
void WillBallOperated::loadParams_() {
    getDynamicParam(&mWaitTime_d, "WaitTime");
    getDynamicParam(&mCommand_d, "Command");
    getDynamicParam(&mBasePos_d, "BasePos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mAttakedChangeDist_s, "AttakedChangeDist");
    getStaticParam(&mIsAttackedTimeAffect_s, "IsAttackedTimeAffect");
}

// NON_MATCHING: the early-out path is emitted at the top of the function with the opposite branch
// polarity instead of being shared at the end; the instruction count and the function size are the
// same.
bool WillBallOperated::handleMessage_(const ksys::Message& message) {
    if (!mMessageReceiver.mReceived && mMessageReceiver.receive(message)) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        mWaitTime = static_cast<float>(mMessageReceiver.mWaitTime);
        return true;
    }

    return false;
}

void WillBallOperated::calc_() {
    if (mMessageReceiver.mReceived && mMessageReceiver.mCommand == 7) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        changeChild("消滅");
        return;
    }

    auto* current = getCurrentChild();
    if (current->isFinished() || current->isFailed()) {
        if (isCurrentChild("持ち上げ")) {
            if (current->isFailed()) {
                getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mBasePos_d, "TargetPos", -1);
                changeChild("ワープ", &pack);
                return;
            }

            changeToStandby();
            return;
        }

        if (isCurrentChild("ワープ")) {
            changeToStandby();
            return;
        }

        isCurrentChild("待機");
        setFinished();
        return;
    }

    if (current->isChangeable() && (isCurrentChild("待機") || isCurrentChild("予兆"))) {
        if (mMessageReceiver.mReceived) {
            ksys::Timer::update(&mWaitTime, -1.0f);
            if (mWaitTime <= 0.0f) {
                switch (mMessageReceiver.mCommand) {
                case 0:
                    if (!isCurrentChild("待機")) {
                        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
                        ksys::act::ai::InlineParamPack pack;
                        pack.addVec3(*mBasePos_d, "TargetPos", -1);
                        changeChild("持ち上げ", &pack);
                    }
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
                    if (!isCurrentChild("予兆"))
                        changeToOmen();
                    break;
                default:
                    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(*mBasePos_d, "TargetPos", -1);
                    changeChild("持ち上げ", &pack);
                    break;
                }

                // Call through the base type so the reset stays a virtual call as in the original.
                mMessageReceiver.reset();
                uking::act::MessageReceiverLink& receiver = mMessageReceiver;
                receiver.resetPayload();
                return;
            }
        }
    }

    auto setTargetPos = [&] {
        sead::Vector3f target_pos;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            accessor.getActorMtx().getTranslation(target_pos);
        }
        current->setDynamicParam(target_pos, "TargetPos");
    };

    if (isCurrentChild("放物攻撃") || isCurrentChild("攻撃")) {
        if (mMessageReceiver.mReceived) {
            switch (mMessageReceiver.mCommand) {
            case 0:
                changeToStandby();
                break;
            case 2:
            case 3:
                break;
            case 5:
                if (isCurrentChild("放物攻撃")) {
                    if (*mIsAttackedTimeAffect_s) {
                        ksys::Timer::update(&mWaitTime, -1.0f);
                        if (!(mWaitTime <= 0.0f)) {
                            setTargetPos();
                            return;
                        }
                    }
                    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor())) {
                        if (0.0f <= *mAttakedChangeDist_s) {
                            ksys::act::ActorLinkConstDataAccess accessor;
                            ksys::act::acquireActor(&bullet->mOwnerLink, &accessor);
                            const sead::Vector3f owner_pos =
                                accessor.getActorMtx().getTranslation();
                            const sead::Vector3f ball_pos = bullet->getMtx().getTranslation();
                            const sead::Vector2f delta(owner_pos.x - ball_pos.x,
                                                       owner_pos.z - ball_pos.z);
                            if (delta.length() < *mAttakedChangeDist_s)
                                changeToLoseConsciousness();
                        } else {
                            changeToLoseConsciousness();
                        }
                    }
                }
                break;
            case 6:
                if (*mIsAttackedTimeAffect_s) {
                    ksys::Timer::update(&mWaitTime, -1.0f);
                    if (!(mWaitTime <= 0.0f)) {
                        setTargetPos();
                        return;
                    }
                }
                if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor())) {
                    if (0.0f <= *mAttakedChangeDist_s) {
                        ksys::act::ActorLinkConstDataAccess accessor;
                        ksys::act::acquireActor(&bullet->mOwnerLink, &accessor);
                        const sead::Vector3f owner_pos = accessor.getActorMtx().getTranslation();
                        const sead::Vector3f ball_pos = bullet->getMtx().getTranslation();
                        const sead::Vector2f delta(owner_pos.x - ball_pos.x,
                                                   owner_pos.z - ball_pos.z);
                        if (delta.length() < *mAttakedChangeDist_s)
                            changeToLoseConsciousness();
                    } else {
                        changeToLoseConsciousness();
                    }
                }
                break;
            case 7:
                getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
                changeChild("消滅");
                break;
            default:
                ksys::xlink::xlinkSearchAndEmit(getActor(), "DisAppear",
                                                ksys::xlink::SearchType::Both, nullptr);
                getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mBasePos_d, "TargetPos", -1);
                changeChild("持ち上げ", &pack);
                break;
            }

            mMessageReceiver.reset();
            uking::act::MessageReceiverLink& receiver = mMessageReceiver;
            receiver.resetPayload();
        }
    } else if (!isCurrentChild("待機") && !isCurrentChild("予兆")) {
        return;
    }

    setTargetPos();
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
