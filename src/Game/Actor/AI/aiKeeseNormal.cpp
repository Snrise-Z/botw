#include "Game/Actor/AI/aiKeeseNormal.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

KeeseNormal::KeeseNormal(const InitArg& arg) : EnemyNormal(arg) {}

KeeseNormal::~KeeseNormal() = default;

bool KeeseNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void KeeseNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void KeeseNormal::changeToCoordinateChild(const ksys::act::BaseProcLink& target) {
    if (auto* awareness = mActor->getAwareness())
        awareness->setSensorScale(1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(target, "TargetActor", -1);
    changeChild("連携", &pack);
}

void KeeseNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (isCurrentChild("連携"))
        out.state = -1;
    else
        EnemyNormal::getNoticeResponse(out, notice_type);
}

void KeeseNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (!isCurrentChild("連携")) {
        EnemyNormal::getNoticeResponseOnChildEnd(out, notice_type);
        return;
    }

    const s32 type = getNoticeType(notice_type);
    switch (type) {
    case 0:
    case 1:
    case 4:
        out.noticeFlags |= 6;
        out.state = type;
        out.flags = 2;
        break;
    default:
        out.state = -1;
        break;
    }
}

bool KeeseNormal::findTerrorSource(TargetInfo* target, NextState& next) {
    return false;
}

void KeeseNormal::leave_() {
    EnemyNormal::leave_();
}

void KeeseNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mRoamHeightFromGlowObj_s, "RoamHeightFromGlowObj");
    getMapUnitParam(&mIsCreateOnFace_m, "IsCreateOnFace");
}

}  // namespace uking::ai
