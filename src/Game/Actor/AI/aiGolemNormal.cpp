#include "Game/Actor/AI/aiGolemNormal.h"

#include <iterator>
#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

// The golem checks for a target that triggers anger right after the first normal notice.
static constexpr s32 cAngerNotice = 9;
static constexpr s32 cNoticeTypes[] = {0, cAngerNotice, 1, 2, 3, 4, 5, 6, 7, 8};

GolemNormal::GolemNormal(const InitArg& arg) : EnemyNormal(arg) {}

GolemNormal::~GolemNormal() = default;

bool GolemNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void GolemNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void GolemNormal::leave_() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mLifeGageState = 4;
    EnemyNormal::leave_();
}

void GolemNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

void GolemNormal::changeToWait() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mLifeGageState = 1;
    EnemyNormal::changeToWait();
}

void GolemNormal::getNoticeResponse(NextState& out, s32 index) {
    if (getNoticeType(index) != cAngerNotice) {
        EnemyNormal::getNoticeResponse(out, index);
        return;
    }
    out.state = isCurrentChild("プレイヤー発見") || isCurrentChild("怒り") ? -1 : cAngerNotice;
}

s32 GolemNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 GolemNormal::getNumNoticeTypes() {
    return std::size(cNoticeTypes);
}

bool GolemNormal::isWaiting() {
    return EnemyNormal::isWaiting() || isCurrentChild("初期待機");
}

void GolemNormal::setNoticeTarget(s32 notice_type, TargetInfo* target) {
    if (notice_type == cAngerNotice)
        setEnemyTarget(mActor, target->mLink, &target->mMtx, nullptr);
    else
        EnemyNormal::setNoticeTarget(notice_type, target);
}

void GolemNormal::onNoticeTargetSet(s32 notice_type, TargetInfo* target) {
    if (notice_type == cAngerNotice)
        changeToAnger();
}

}  // namespace uking::ai
