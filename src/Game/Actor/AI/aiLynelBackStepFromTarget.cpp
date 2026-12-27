#include "Game/Actor/AI/aiLynelBackStepFromTarget.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

LynelBackStepFromTarget::LynelBackStepFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelBackStepFromTarget::~LynelBackStepFromTarget() = default;

bool LynelBackStepFromTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the back-step position follows the parameter pack on the stack instead of preceding
// it.
void LynelBackStepFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    if (findBackStepPos(&pos)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("バックステップ", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("後退不能", &pack);
    }
}

void LynelBackStepFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelBackStepFromTarget::loadParams_() {
    getStaticParam(&mMoveDistMin_s, "MoveDistMin");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mAddCheckAngle_s, "AddCheckAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the three probes share one successful position copy, changing the order of the
// distance checks relative to the success block and the placement of the vector temporaries.
bool LynelBackStepFromTarget::findBackStepPos(sead::Vector3f* out) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto back = pos;
    back -= *mTargetPos_d;
    back.y = 0.0f;
    back.normalize();

    sead::Vector3f reached;
    const auto can_step = [&](const sead::Vector3f& dir) {
        return act::checkNavMeshLineOfSightFromPosAlongDir2Maybe(*mMoveDist_s, -1.0f, -1.0f, -1.0f,
                                                                 mActor, pos, dir, &reached, -1) ||
               (reached - pos).length() > *mMoveDistMin_s;
    };
    if (!can_step(back)) {
        auto left = back;
        sead::rotateY(&left, *mAddCheckAngle_s);
        if (!can_step(left)) {
            auto right = back;
            sead::rotateY(&right, -*mAddCheckAngle_s);
            if (!can_step(right))
                return false;
        }
    }
    *out = reached;
    return true;
}

}  // namespace uking::ai
