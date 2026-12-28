#include "Game/Actor/AI/aiSiteBossSpearLifeSelector.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SiteBossSpearLifeSelector::SiteBossSpearLifeSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossSpearLifeSelector::~SiteBossSpearLifeSelector() = default;

bool SiteBossSpearLifeSelector::init_(sead::Heap*) {
    mPattern = 0;
    return true;
}

void SiteBossSpearLifeSelector::enter_(ksys::act::ai::InlineParamPack*) {
    if (mPattern == 0) {
        auto* boss = sead::DynamicCast<act::SiteBoss>(mActor);
        if (boss && boss->mFlags.isOnBit(8)) {
            if (act::checkHpRate(mActor, *mPatternChangeLife3_s))
                mPattern = 3;
            else if (act::checkHpRate(mActor, *mPatternChangeLife2_s))
                mPattern = 2;
            else
                mPattern = 1;

            if (auto* site_boss = sead::DynamicCast<act::SiteBoss>(mActor))
                site_boss->mFlags.reset(0xc);
        }
    }
    changeToPatternChildByHpRate();
}

inline void SiteBossSpearLifeSelector::changeToPatternChild(const char* name) {
    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsAttackPatternFixed", -1);
    changeChild(name, &pack);
}

void SiteBossSpearLifeSelector::changeToPatternChildByHpRate() {
    auto* boss = sead::DynamicCast<act::SiteBoss>(mActor);
    if (!boss)
        return;

    switch (mPattern) {
    case 0:
        changeToPatternChild("パターン0");
        break;
    case 1:
        if (act::checkHpRate(mActor, *mPatternChangeLife3_s)) {
            changeToPattern3Child();
            mPattern = 3;
        } else if (act::checkHpRate(mActor, *mPatternChangeLife2_s) || boss->mFlags.isOnBit(3)) {
            changeToPattern2Child();
            mPattern = 2;
        } else {
            changeToPattern1Child();
        }
        break;
    case 2:
        if (act::checkHpRate(mActor, *mPatternChangeLife3_s) || boss->mFlags.isOnBit(3)) {
            changeToPattern3Child();
            mPattern = 3;
        } else {
            changeToPattern2Child();
        }
        break;
    default:
        changeToPattern3Child();
        break;
    }
}

void SiteBossSpearLifeSelector::calc_() {
    if (!getCurrentChild())
        return;
    if (getCurrentChild()->isFinished())
        setFinished();
    else if (getCurrentChild()->isFailed())
        setFailed();
}

void SiteBossSpearLifeSelector::changeToPattern3Child() {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mFlags.resetBit(16);
    changeToPatternChild("パターン3");
}

void SiteBossSpearLifeSelector::changeToPattern2Child() {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mFlags.resetBit(16);
    changeToPatternChild("パターン2");
}

void SiteBossSpearLifeSelector::changeToPattern1Child() {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mFlags.resetBit(16);
    changeToPatternChild("パターン1");
}

bool SiteBossSpearLifeSelector::isFailed() const {
    return getCurrentChild() && getCurrentChild()->isFailed();
}

bool SiteBossSpearLifeSelector::isFinished() const {
    return getCurrentChild() && getCurrentChild()->isFinished();
}

void SiteBossSpearLifeSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossSpearLifeSelector::loadParams_() {
    getStaticParam(&mPatternChangeLife2_s, "PatternChangeLife2");
    getStaticParam(&mPatternChangeLife3_s, "PatternChangeLife3");
}

}  // namespace uking::ai
