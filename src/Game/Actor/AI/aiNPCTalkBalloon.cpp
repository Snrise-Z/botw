#include "Game/Actor/AI/aiNPCTalkBalloon.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/NPC/actNpcBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

NPCTalkBalloon::NPCTalkBalloon(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCTalkBalloon::~NPCTalkBalloon() {
    ;
}

void NPCTalkBalloon::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsBalloonShown = false;
    mDurationTimer.reset(*mDurationTime_s * 30.0f, -1.0f);
    mDelayTimer.reset(*mDelayFrame_s, -1.0f);
    mAttentionASName = sead::SafeString();

    // NPCs may provide their own AS name for the "注目" child.
    if (auto* npc = sead::DynamicCast<uking::act::NPCBase>(mActor))
        mAttentionASName = npc->mWaitASName;

    changeToTurnAroundChild();
}

void NPCTalkBalloon::changeToTurnAroundChild() {
    // Only the horizontal direction to the target position matters for the turn.
    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, sead::Vector3f::ey, dir,
                                         sead::Vector3f::ez);
    const sead::Vector3f target_rot(0.0f, angle * axis.y, 0.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addVec3(target_rot, "TargetRot", -1);
    changeChild("振り向く", &pack);
}

// NON_MATCHING: pure codegen difference. The setup of the "DynASName" key string is shared by
// the two addPointer arms: the original emits it inside both arms, while this build sinks it
// below their merge point and therefore also performs the cstr() call of the AS name before it.
// The remaining differences are instruction scheduling of independent loads and stores (the
// FixedSafeString vtable and terminator loads, and the label offset being split over two
// additions instead of one). The branches taken, the compared values and the computed results
// are identical.
void NPCTalkBalloon::calc_() {
    if (mIsBalloonShown && !(mDurationTimer.value <= sead::Mathf::epsilon()))
        mDurationTimer.update();

    if (isCurrentChild("振り向く")) {
        if (getCurrentChild()->isFinished()) {
            ksys::act::ai::InlineParamPack pack;
            if (mAttentionASName.isEmpty()) {
                pack.addPointer(const_cast<char*>("Wait"), "DynASName",
                                ksys::AIDefParamType::String, -1);
            } else {
                pack.addPointer(const_cast<char*>(mAttentionASName.cstr()), "DynASName",
                                ksys::AIDefParamType::String, -1);
            }
            changeChild("注目", &pack);
        }

        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        return;
    }

    if (!isCurrentChild("注目"))
        return;

    if (mIsBalloonShown) {
        // Keep the balloon on screen until either the AS or the duration timer has ended.
        if (!checkAS(0, 0)) {
            if (!mActor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isFinished))
                return;
            if (!(mDurationTimer.value <= sead::Mathf::epsilon()))
                return;
        }

        setFinished();
        return;
    }

    // Wait for the delay timer to run out before opening the balloon.
    mDelayTimer.update();
    if (!(mDelayTimer.value <= sead::Mathf::epsilon()))
        return;

    auto* ui = ksys::ui::UI::instance();
    if (!ui)
        return;

    // Message IDs have the form "MessageSet:Label".
    const s32 separator_idx = mMessageId_d.rfindIndex(":");
    if (separator_idx >= 1) {
        sead::FixedSafeString<64> message_set;
        message_set.copy(mMessageId_d, separator_idx);
        const sead::SafeString label(mMessageId_d.cstr() + separator_idx + 1);
        ui->openBalloon(message_set, label, mActor, 30.0f, false);
        mIsBalloonShown = true;
    } else {
        setFailed();
    }
}

void NPCTalkBalloon::leave_() {
    auto* ui = ksys::ui::UI::instance();
    if (!ui)
        return;

    // Only close the balloon if it belongs to this AI's actor.
    if (!ui->isBalloonOpenForActor(mActor))
        return;

    ui->closeBalloonForActor(mActor, false);
}

void NPCTalkBalloon::loadParams_() {
    getStaticParam(&mDurationTime_s, "DurationTime");
    getStaticParam(&mDelayFrame_s, "DelayFrame");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
