#include "Game/Actor/AI/aiNpcMoveToAnchor.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

NpcMoveToAnchor::NpcMoveToAnchor(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NpcMoveToAnchor::~NpcMoveToAnchor() {
    ;
}

bool NpcMoveToAnchor::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler materialises the AS key selection (between
// the "Walk" default and the dynamic key) before building the parameter pack and keeps it live,
// while the original recomputes it at the addPointer call. The computed values are identical.
void NpcMoveToAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::map::Object* obj =
        ksys::act::findLinkReferenceObj(getActor(), mAnchorName_d, mAnchorUniqueName_d, nullptr);
    if (!obj) {
        setFailed();
        return;
    }

    sead::Vector3f target_pos = obj->getTranslate();
    mTargetPos = target_pos;
    mRotate = obj->getRotate();

    const char* as_key = mASKeyName_d.isEmpty() ? "Walk" : mASKeyName_d.getStringTop();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    pack.addPointer(const_cast<char*>(as_key), "DynASKeyName", ksys::AIDefParamType::String, -1);
    changeChild("移動", &pack);
}

void NpcMoveToAnchor::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. When the parameter pack local of the "アンカー接近"
// branch is cleaned up, the compiler numbers that loop with a different temporary than the
// original did. The code and behaviour are identical.
void NpcMoveToAnchor::calc_() {
    if (isFinished() || isFailed()) {
        uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
        uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);
        return;
    }

    if (isCurrentChild("移動")) {
        if (getCurrentChild()->isFinished()) {
            if (*mIsAlignmentAnchor_d) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mTargetPos, "TargetPos", -1);
                changeChild("アンカー接近", &pack);
                return;
            }

            if (*mIsTurnToAnchorDir_d) {
                ksys::act::ai::InlineParamPack pack;
                const sead::Vector3f pos = getActor()->getMtx().getTranslation();
                pack.addVec3(pos, "TargetPos", -1);
                pack.addVec3(mRotate, "TargetRot", -1);
                changeChild("振り向く", &pack);
            } else {
                setFinished();
                return;
            }
        }
    } else if (isCurrentChild("振り向く")) {
        if (getCurrentChild()->isFinished())
            setFinished();
        return;
    } else if (isCurrentChild("アンカー接近")) {
        if (getCurrentChild()->isFinished()) {
            if (*mIsTurnToAnchorDir_d) {
                ksys::act::ai::InlineParamPack pack;
                const sead::Vector3f pos = getActor()->getMtx().getTranslation();
                pack.addVec3(pos, "TargetPos", -1);
                pack.addVec3(mRotate, "TargetRot", -1);
                changeChild("振り向く", &pack);
            } else {
                setFinished();
            }
        }
    } else {
        return;
    }

    if (getCurrentChild()->isFailed())
        setFailed();
}

void NpcMoveToAnchor::loadParams_() {
    getDynamicParam(&mIsTurnToAnchorDir_d, "IsTurnToAnchorDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
    getDynamicParam(&mASKeyName_d, "ASKeyName");
}

}  // namespace uking::ai
