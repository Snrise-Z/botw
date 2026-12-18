#include "Game/Actor/AI/aiSiteBossGaleArrowRoot.h"

#include "Game/Actor/System/actActorAtk.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

SiteBossGaleArrowRoot::SiteBossGaleArrowRoot(const InitArg& arg) : WithoutWeaponArrow(arg) {}

SiteBossGaleArrowRoot::~SiteBossGaleArrowRoot() = default;

bool SiteBossGaleArrowRoot::init_(sead::Heap* heap) {
    return WithoutWeaponArrow::init_(heap);
}

void SiteBossGaleArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    WithoutWeaponArrow::enter_(params);
}

void SiteBossGaleArrowRoot::leave_() {
    WithoutWeaponArrow::leave_();
}

void SiteBossGaleArrowRoot::loadParams_() {
    WithoutWeaponArrow::loadParams_();
}

void SiteBossGaleArrowRoot::calc_() {
    WithoutWeaponArrow::calc_();
}

bool SiteBossGaleArrowRoot::checkAttackInfoHits(bool* hit_child_device, bool*) {
    if (!uking::act::hasAttackInfo(mActor))
        return false;

    const s32 num = uking::act::getNumAttackInfo(mActor);
    bool result = true;
    for (s32 i = 0; i < num; ++i) {
        uking::act::AttackInfo* info = uking::act::getAttackInfo(mActor, i);
        if (!info)
            continue;

        if (!info->mProcLink.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->mProcLink, &accessor);
        if (accessor.getName() == "Enemy_SiteBoss_Bow_ChildDevice") {
            *hit_child_device = true;
            result = false;
        }
    }
    return result;
}

}  // namespace uking::ai
