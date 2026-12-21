#include "Game/Actor/AI/aiSiteBossSwordRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

SiteBossSwordRoot::SiteBossSwordRoot(const InitArg& arg) : SiteBossRoot(arg) {}

SiteBossSwordRoot::~SiteBossSwordRoot() = default;

bool SiteBossSwordRoot::init_(sead::Heap* heap) {
    if (!SiteBossRoot::init_(heap))
        return false;

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        // Site bosses tagged EnemySiteBoss_R always use the strongest scale; the other sword
        // bosses use the scale for remaining or non-remaining bosses.
        const bool is_tagged = ksys::act::hasTag(mActor, ksys::act::tags::EnemySiteBoss_R);
        const u32 strength_scale_type = is_tagged ? 10 : (*mIsRemainBoss_s ? 2 : 6);
        site_boss->mStrengthScaleType = strength_scale_type;
        site_boss->mChildActors.mIsIgnoreHeightOffset = (strength_scale_type & 0xc) == 4;

        const s32 life_threshold =
            *mAddAttackPower_s * uking::act::getNumberOfClearedRemains() + 24;
        const s32 life_drop_threshold = static_cast<s32>(static_cast<f32>(life_threshold) * 0.8f);
        site_boss->mTalkHint.init(2, life_threshold, life_drop_threshold);
    }

    return true;
}

void SiteBossSwordRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossRoot::enter_(params);

    uking::act::SiteBoss::sendMessageToLinkedActors(
        static_cast<uking::act::SiteBoss*>(sead::DynamicCast<uking::act::Enemy>(mActor)), mActor);

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        const bool is_tagged = ksys::act::hasTag(mActor, ksys::act::tags::EnemySiteBoss_R);
        site_boss->mStrengthScaleType = is_tagged ? 10 : (*mIsRemainBoss_s ? 2 : 6);
        site_boss->mStateFlags.set(0x50);
    }
}

void SiteBossSwordRoot::calc_() {
    SiteBossRoot::calc_();

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor)) {
        if (site_boss->mFlags.isOn(0x30))
            site_boss->emitElecSwordSLink();
        else if (site_boss->mFlags.isOnBit(1))
            site_boss->fadeElecSwordSLink();

        if (site_boss->mStateFlags.isOnBit(2))
            site_boss->fadeLightShieldELink();
        else
            site_boss->emitLightShieldELink();

        if (site_boss->mFlags.isOffBit(4)) {
            site_boss->setWeaponChemicalEnabled(false);
            site_boss->setShieldChemicalActive(false);
        }
    }
}

void SiteBossSwordRoot::leave_() {
    SiteBossRoot::leave_();
}

void SiteBossSwordRoot::loadParams_() {
    SiteBossRoot::loadParams_();
}

}  // namespace uking::ai
