#include "Game/Actor/AI/aiNPCMoveToRailPoint.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

NPCMoveToRailPoint::NPCMoveToRailPoint(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCMoveToRailPoint::~NPCMoveToRailPoint() {
    ;
}

bool NPCMoveToRailPoint::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCMoveToRailPoint::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::map::Rail* rail = mRailUniqueName_d.isEmpty() ? getActor()->getRail(0) :
                                                          getActor()->getRail(mRailUniqueName_d);
    if (!rail || *mRailPointIndex_d < 0 || *mRailPointIndex_d >= rail->getNumPoints()) {
        setFailed();
        return;
    }

    rail->calcTranslate(&mTargetPos, *mRailPointIndex_d);
    mRotate = rail->getPointRotate(*mRailPointIndex_d);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    {
        sead::SafeString key("DynASKeyName");
        pack.addPointer(const_cast<char*>(mASName_d.cstr()), key, ksys::AIDefParamType::String, -1);
    }
    changeChild("移動", &pack);
}

void NPCMoveToRailPoint::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NPCMoveToRailPoint::calc_() {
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

            if (*mIsTurnToRailPointDir_d) {
                ksys::act::ai::InlineParamPack pack;
                const sead::Vector3f pos = getActor()->getMtx().getTranslation();
                pack.addVec3(pos, "TargetPos", -1);
                pack.addVec3(mRotate, "TargetRot", -1);
                changeChild("振り向く", &pack);
                return;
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
            if (*mIsTurnToRailPointDir_d) {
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

void NPCMoveToRailPoint::loadParams_() {
    getDynamicParam(&mRailPointIndex_d, "RailPointIndex");
    getDynamicParam(&mIsTurnToRailPointDir_d, "IsTurnToRailPointDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mRailUniqueName_d, "RailUniqueName");
    getDynamicParam(&mASName_d, "ASName");
}

}  // namespace uking::ai
