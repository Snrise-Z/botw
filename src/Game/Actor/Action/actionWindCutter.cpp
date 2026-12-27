#include "Game/Actor/Action/actionWindCutter.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actBullet.h"

namespace uking::action {

WindCutter::WindCutter(const InitArg& arg) : EmitAttackBase(arg) {}

WindCutter::~WindCutter() = default;

bool WindCutter::init_(sead::Heap* heap) {
    return EmitAttackBase::init_(heap);
}

void WindCutter::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (!*mIsLevelOneScaleOne_s || *mAttackLevel_m >= 2) {
        const f32 factor =
            *mLevelBaseScaleAdd_s + *mLevelScaleMult_s * sead::Mathi::max(*mAttackLevel_m, 0);
        actor->getScale() = actor->getScale() * factor;
    }

    EmitAttackBase::enter_(params);
    if (auto* bullet = sead::DynamicCast<act::Bullet>(actor))
        bullet->mFlags |= 1;
    mFirstUpdate = true;
}

void WindCutter::leave_() {
    EmitAttackBase::leave_();
    if (auto* bullet = sead::DynamicCast<act::Bullet>(mActor))
        bullet->mFlags &= ~1;
}

void WindCutter::loadParams_() {
    EmitAttackBase::loadParams_();
    getStaticParam(&mLevelAtkMult_s, "LevelAtkMult");
    getStaticParam(&mLevelBaseScaleAdd_s, "LevelBaseScaleAdd");
    getStaticParam(&mLevelRangeMult_s, "LevelRangeMult");
    getStaticParam(&mLevelScaleMult_s, "LevelScaleMult");
    getStaticParam(&mIsLevelOneScaleOne_s, "IsLevelOneScaleOne");
    getMapUnitParam(&mAttackLevel_m, "AttackLevel");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getAITreeVariable(&mAttackAttrEventKill_a, "AttackAttrEventKill");
}

void WindCutter::calc_() {
    EmitAttackBase::calc_();
}

u32 WindCutter::getAttackType() {
    return 1;
}

f32 WindCutter::getRange() {
    const f32 range = EmitAttackBase::getRange();
    const s32 level = sead::Mathi::max(*mAttackLevel_m, 0);
    return range * level * *mLevelRangeMult_s;
}

s32 WindCutter::getAttackPower() {
    const u32 power = *mAttackPower_m;
    const u32 level = sead::Mathi::max(*mAttackLevel_m, 0);
    return s32(power * level * u32(*mLevelAtkMult_s));
}

s32 WindCutter::getAttackDirType() {
    if (sead::IsDerivedFrom<act::Bullet>(mActor))
        return *mAttackDirType_m;
    return EmitAttackBase::getAttackDirType();
}

u32 WindCutter::getAttackAttr() {
    u32 attr = EmitAttackBase::getAttackAttr();
    if (*mAttackAttrEventKill_a)
        attr |= 0x40000000;
    return attr;
}

}  // namespace uking::action
