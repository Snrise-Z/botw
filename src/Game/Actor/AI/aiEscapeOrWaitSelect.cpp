#include "Game/Actor/AI/aiEscapeOrWaitSelect.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

EscapeOrWaitSelect::EscapeOrWaitSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EscapeOrWaitSelect::~EscapeOrWaitSelect() = default;

bool EscapeOrWaitSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: The escape position and the temporary TargetPos keys occupy different
// stack slots in the two child-selection paths.
void EscapeOrWaitSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    if (findEscapePos(&pos)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("逃走", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("待機", &pack);
    }
}

void EscapeOrWaitSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EscapeOrWaitSelect::loadParams_() {
    getStaticParam(&mEscapeRange_s, "EscapeRange");
    getStaticParam(&mEscapeMoveDistMin_s, "EscapeMoveDistMin");
    getStaticParam(&mEscapeMoveDistMax_s, "EscapeMoveDistMax");
    getStaticParam(&mCheckBackAngle_s, "CheckBackAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: Clang loads CheckBackAngle before negating the first direction component
// rather than after it, using a different register for that component.
bool EscapeOrWaitSelect::findEscapePos(sead::Vector3f* out) const {
    const auto pos = mActor->getMtx().getTranslation();
    auto dir = *mTargetPos_d - pos;
    dir.y = 0.0f;
    if (dir.normalize() > *mEscapeRange_s)
        return false;

    const f32 angle = *mCheckBackAngle_s;
    for (const f32 offset : {0.0f, angle, -angle}) {
        auto escape_dir = -dir;
        sead::rotateY(&escape_dir, offset);
        sead::Vector3f hit;
        if (uking::act::checkNavMeshLineOfSightFromActorAlongDir(
                mActor, escape_dir, &hit, -1, *mEscapeMoveDistMax_s, -1.0f, -1.0f, -1.0f) ||
            (sead::Mathf::sqrt(ksys::util::sqXZDistance(hit, pos)) > *mEscapeMoveDistMin_s &&
             sead::Mathf::sqrt(ksys::util::sqXZDistance(hit, *mTargetPos_d)) > *mEscapeRange_s)) {
            *out = hit;
            return true;
        }
    }
    return false;
}

void EscapeOrWaitSelect::calc_() {}

}  // namespace uking::ai
