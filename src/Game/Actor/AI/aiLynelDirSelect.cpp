#include "Game/Actor/AI/aiLynelDirSelect.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelDirSelect::LynelDirSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelDirSelect::~LynelDirSelect() = default;

bool LynelDirSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool LynelDirSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool LynelDirSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelDirSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);

    switch (calcTargetDirIndex()) {
    case 0:
        changeChild("前", &pack);
        break;
    case 1:
        changeChild("後", &pack);
        break;
    case 2:
        changeChild("左", &pack);
        break;
    case 3:
        changeChild("右", &pack);
        break;
    default:
        break;
    }
}

void LynelDirSelect::getTargetDirIndex() {}

// NON_MATCHING: codegen only. The basis vectors of the actor's matrix and the translation are
// accumulated in a different order and the intermediate direction vectors are kept in different
// places, and the way the negation of the back-facing dot product is distributed over its
// products also differs. The directions, the normalisations, the cosine comparisons and the
// returned indices are identical.
s32 LynelDirSelect::calcTargetDirIndex() {
    const sead::Matrix34f& mtx = mActor->getMtx();

    sead::Vector3f forward = mtx.getBase(2);
    if (*mIsCheckOnlyXZ_s)
        forward.y = 0.0f;
    forward.normalize();

    sead::Vector3f offset(0.0f, 0.0f, *mBasePosOffsetFront_s);
    sead::Vector3f dir = *mTargetPos_d - (mtx.getBase(0) * offset.x + mtx.getBase(1) * offset.y +
                                          mtx.getBase(2) * offset.z + mtx.getTranslation());
    if (*mIsCheckOnlyXZ_s)
        dir.y = 0.0f;
    dir.normalize();

    if (forward.dot(dir) >= sead::Mathf::cos(*mFrontAngle_s))
        return 0;

    offset.z = -*mBasePosOffsetBack_s;
    dir = *mTargetPos_d - (mtx.getBase(0) * offset.x + mtx.getBase(1) * offset.y +
                           mtx.getBase(2) * offset.z + mtx.getTranslation());
    if (*mIsCheckOnlyXZ_s)
        dir.y = 0.0f;
    dir.normalize();

    if ((-forward).dot(dir) >= sead::Mathf::cos(*mBackAngle_s))
        return 1;

    dir = *mTargetPos_d - mtx.getTranslation();
    if (*mIsCheckOnlyXZ_s)
        dir.y = 0.0f;
    dir.normalize();

    return forward.z * dir.x - forward.x * dir.z < 0.0f ? 3 : 2;
}

void LynelDirSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelDirSelect::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void LynelDirSelect::loadParams_() {
    getStaticParam(&mBasePosOffsetFront_s, "BasePosOffsetFront");
    getStaticParam(&mBasePosOffsetBack_s, "BasePosOffsetBack");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mIsCheckOnlyXZ_s, "IsCheckOnlyXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
