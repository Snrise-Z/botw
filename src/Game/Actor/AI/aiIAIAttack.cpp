#include "Game/Actor/AI/aiIAIAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

IAIAttack::IAIAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

IAIAttack::~IAIAttack() = default;

bool IAIAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IAIAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    checkNavLineOfSightToLROffsetTargetPos(&pos);

    if (*mIsAbleSkipNear_s && isTargetWithinAttackRange(pos))
        changeToSlashChild(pos);
    else
        changeToRunUp(pos);
}

void IAIAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool IAIAttack::isChangeable() const {
    return false;
}

// NON_MATCHING: pure codegen difference. The compiler keeps the normalized direction vector in
// registers instead of writing it to the stack and stores some vector components as a pair, so
// some redundant stores present in the original are missing; the values written to the output are
// identical.
void IAIAttack::checkNavLineOfSightToLROffsetTargetPos(sead::Vector3f* out) {
    auto* actor = getActor();

    sead::Vector3f dir = *mTargetPos_d - actor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    sead::Vector3f offset(-dir.z, 0.0f, dir.x);
    offset *= *mOffsetLR_s;
    offset += *mTargetPos_d;
    if (uking::act::checkNavMeshLineOfSightFromPosToTargetSimple(actor, *mTargetPos_d, offset, out))
        *out = offset;
}

void IAIAttack::calc_() {
    sead::Vector3f pos;
    checkNavLineOfSightToLROffsetTargetPos(&pos);

    auto* child = getCurrentChild();
    child->setDynamicParam(pos, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("駆け寄り")) {
            if (isTargetWithinAttackRange(pos))
                changeToSlashChild(pos);
            else
                setFailed();
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (isTargetWithinAttackRange(pos))
            changeToSlashChild(pos);
        else if (isTargetOutsideFrontAngle())
            setFailed();
    }
}

void IAIAttack::changeToRunUp(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("駆け寄り", &pack);
}

void IAIAttack::changeToSlashChild(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("斬り付け", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler emits the unordered form of the
// floating-point "less than" comparison while the original emits the ordered form; the result is
// identical for the finite values compared here.
bool IAIAttack::isTargetOutsideFrontAngle() {
    auto* actor = getActor();
    sead::Vector3f dir = actor->getMtx().getTranslation() - *mTargetPos_d;
    dir.negate();  // direction from the actor to the target
    dir.normalize();
    return dir.dot(actor->getMtx().getBase(2)) < sead::Mathf::cos(*mTiredAngle_s);
}

// NON_MATCHING: pure codegen difference. The vector component loads and stores are scheduled and
// paired differently, and an equivalent branch condition is chosen; the distances computed and
// the result are identical.
bool IAIAttack::isTargetWithinAttackRange(const sead::Vector3f&) {
    auto* actor = getActor();
    const sead::Matrix34f& mtx = actor->getMtx();

    sead::Vector3f delta = mtx.getTranslation();
    delta -= *mTargetPos_d;
    const sead::Vector3f forward = mtx.getBase(2);

    sead::Vector3f plane_delta;
    sead::Vector3f front_delta;
    ksys::util::projectOnPlane(&plane_delta, delta, forward);
    ksys::util::projectOnNormal(&front_delta, delta, forward);

    const f32 range = uking::act::getWeaponAttackRange(actor, *mWeaponIdx_s);
    if (plane_delta.x * plane_delta.x + plane_delta.z * plane_delta.z >=
        (range + *mCloseDistLR_s) * (range + *mCloseDistLR_s))
        return false;
    return front_delta.x * front_delta.x + front_delta.z * front_delta.z <
           (range + *mClsoeDistFB_s) * (range + *mClsoeDistFB_s);
}

// NON_MATCHING: pure codegen difference. The compiler assigns the parameter loaders to different
// registers and uses a different stack slot for the parameter key string; the same parameters are
// loaded in the same order.
void IAIAttack::loadParams_() {
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mCloseDistLR_s, "CloseDistLR");
    getStaticParam(&mClsoeDistFB_s, "ClsoeDistFB");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
}

}  // namespace uking::ai
