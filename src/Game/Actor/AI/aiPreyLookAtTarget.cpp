#include "Game/Actor/AI/aiPreyLookAtTarget.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: codegen only. The compiler emits the stores that zero-initialise the members in a
// different order: the flag byte is written before the three pointers instead of after them.
PreyLookAtTarget::PreyLookAtTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PreyLookAtTarget::~PreyLookAtTarget() = default;

bool PreyLookAtTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The compiler schedules the copy of mTargetPos_d and the loads of the
// actor position in a different order, and assigns different registers and stack slots to the
// rotation temporaries. The values and control flow are identical and the function size matches.
void PreyLookAtTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mLookAtPos = *mTargetPos_d;

    // Prey that is listening ("Hearing") keeps turning continuously, everything else just turns.
    const bool is_hearing = mActor->getASList()->getCurrentASName(0, 0).startsWith("Hearing");

    if (!is_hearing) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

        sead::Vector3f dir = mLookAtPos - actor_pos;
        dir.y = 0.0f;
        const f32 dist = dir.normalize();

        const sead::Vector3f forward = mActor->getMtx().getBase(2);
        const f32 limit_angle = *mLimitAngle_s;
        if (forward.dot(dir) < sead::Mathf::cos(limit_angle)) {
            const f32 cross = forward.z * dir.x - forward.x * dir.z;
            const f32 sign = cross >= 0.0f ? 1.0f : -1.0f;
            const f32 angle = limit_angle * sign;

            sead::Matrix33f rotation;
            rotation.makeR(sead::Vector3f(0.0f, angle, 0.0f));
            sead::Vector3f rotated = rotation * forward;
            const f32 rotated_len = rotated.length();
            if (rotated_len > 0.0f)
                rotated *= dist / rotated_len;
            mLookAtPos = actor_pos + rotated;
        }
    }

    // Keep the look-at position from being below the actor's previous height, but raise it slowly.
    if (mLookAtPos.y < mActor->getPreviousPos2().y) {
        mLookAtPos.y += sead::Mathf::clampMax(mActor->getPreviousPos2().y - mLookAtPos.y, 1.0f);
    }

    setBoneControlLookAtPos(mActor, mLookAtPos);

    mRestoreAwarenessEventFlag = false;
    if (auto* awareness = mActor->getAwareness())
        mRestoreAwarenessEventFlag = (awareness->mEventFlags & 2) != 0;

    if (is_hearing) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mLookAtPos, "TargetPos", -1);
        changeChild("連続ふり向き", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mLookAtPos, "TargetPos", -1);
        changeChild("ふり向き", &pack);
    }
}

void PreyLookAtTarget::calc_() {
    if (*mIsUpdateViewPos_s)
        getCurrentChild()->setDynamicParam(mLookAtPos, "TargetPos");

    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ふり向き") || isCurrentChild("連続ふり向き")) {
            if (auto* awareness = mActor->getAwareness()) {
                if (mRestoreAwarenessEventFlag)
                    awareness->mEventFlags &= ~2;
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mLookAtPos, "TargetPos", -1);
            changeChild("警戒", &pack);
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else {
        // The child is still running; the original polls isChangeable() and ignores the result.
        child->isChangeable();
    }
}

void PreyLookAtTarget::leave_() {
    clearBoneControlLookAt(mActor);

    if (auto* awareness = mActor->getAwareness()) {
        if (mRestoreAwarenessEventFlag)
            awareness->mEventFlags |= 2;
    }
}

void PreyLookAtTarget::loadParams_() {
    getStaticParam(&mLimitAngle_s, "LimitAngle");
    getStaticParam(&mIsUpdateViewPos_s, "IsUpdateViewPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
